# Wipeout 64 (USA, Rev 00) – analiza logiki gry

Dokumentacja wygenerowana z deasemblacji `asm/code.s` (978 funkcji, ok. 130 tys. instrukcji) oraz napisów z ROM-u.

## Spis tematyczny

Numeracja plików jest stała (odwołania „doc NN" w tekście i kodzie), a poniżej pliki pogrupowane według tematu.

## 1. Wprowadzenie i architektura

| nr | plik | zawartość |
|---|---|---|
| 01 | [01_architektura.md](01_architektura.md) | Wątki, pętla gry, stany, przepływ klatki, pamięć, pliki, wejście/wibracje, grafika |
| 02 | [02_struktury.md](02_struktury.md) | Struktury i najważniejsze zmienne (opcje wyścigu, statek, kamera, sterta) |
| 03 | [03_moduly.md](03_moduly.md) | Podział na oryginalne pliki źródłowe (z napisów assert) |
| 06 | [06_renderowanie.md](06_renderowanie.md) | Renderowanie: klatka, zadania RSP, segmenty, viewporty, listy materiałów, tekstury, tryby RDP |
| 15 | [15_mapa_kodu_gry_skrot.md](15_mapa_kodu_gry_skrot.md) | Skrót wiedzy o kodzie gry: pamięć/hooki, statki, kody, HUD, pauza, kamera, nieznane |

## 2. Statki: fizyka, zachowanie, stan, pola

| nr | plik | zawartość |
|---|---|---|
| 08 | [08_fizyka_statkow.md](08_fizyka_statkow.md) | Fizyka statków, struktura statku, zachowania |
| 18 | [18_zachowanie_statkow.md](18_zachowanie_statkow.md) | Callbacki zachowania statków (+0x104): animacja startowa, stan D_800A9EC0 |
| 19 | [19_stan_zniszczenia_statku.md](19_stan_zniszczenia_statku.md) | Tablica D_800A9EC0: stan zniszczenia statku, wszystkie miejsca użycia |
| 20 | [20_krok_fizyki_statku.md](20_krok_fizyki_statku.md) | func_8001DB1C: krok fizyki/kolizji statku (żywego i zniszczonego) |
| 34 | [34_pola_statku.md](34_pola_statku.md) | pola statku +0x98/+0x9C/+0xB2/+0xE4: dostępy i potwierdzone zachowania |
| 58 | [58_shipbehavior_c_zarys.md](58_shipbehavior_c_zarys.md) | ShipBehavior_C 0x80021D00–0x80022F28 – zarys sekcji |
| 29 | [29_shipbehavior_c_poczatek.md](29_shipbehavior_c_poczatek.md) | ShipBehavior_C: początek funkcji, tempo AI, Challenge |
| 30 | [30_ai_funkcje_pomocnicze.md](30_ai_funkcje_pomocnicze.md) | AI: kolejność statków, punkt docelowy toru, rywal |
| 31 | [31_geometria_toru.md](31_geometria_toru.md) | `func_8001812C` (pozycja wierzchołka), `func_800231E8` (położenie poprzeczne statku) |
| 76 | [76_modele_lod_statkow.md](76_modele_lod_statkow.md) | Zawsze najlepszy model statków (LOD0) |

## 3. Wyścig: checkpointy, timer, meta, tryby, flagi

| nr | plik | zawartość |
|---|---|---|
| 11 | [11_hud_timery_60fps.md](11_hud_timery_60fps.md) | Timer checkpointu (func_800339C0), stan zmieniany w RaceRender, pady, kamera, architektura 60 FPS |
| 12 | [12_bron_sterowanie_timer_notatki.md](12_bron_sterowanie_timer_notatki.md) | Pad, zbocza przyciskow, bron, timer checkpointu - stan prac i diagnostyka |
| 21 | [21_checkpointy_czas.md](21_checkpointy_czas.md) | Dodawanie czasu na checkpointach (func_800339C0), Time Trial, odliczanie |
| 22 | [22_timer_wyscigu.md](22_timer_wyscigu.md) | Timer wyścigu: adresy, sygnał ostrzegawczy, liczba checkpointów na tor |
| 24 | [24_meta_wyscigu.md](24_meta_wyscigu.md) | Meta wyścigu: ship+0xFC, tabela okrążeń D_80091DE0 |
| 17 | [17_tryby_gry.md](17_tryby_gry.md) | Tryby gry (`g_gameType`), tablica menu GAME SELECT, podtypy wyzwań |
| 25 | [25_flaga_aktualizacji_encji.md](25_flaga_aktualizacji_encji.md) | Flaga D_8008A9D0: okno aktualizacji encji/broni w RaceRender |
| 26 | [26_przebieg_encji_raceRender.md](26_przebieg_encji_raceRender.md) | DrawShips i func_800368E0: przebieg po 52 encjach w RaceRender |
| 27 | [27_wygaszanie_efektow_slotow.md](27_wygaszanie_efektow_slotow.md) | func_80043538: wygaszanie liczników efektów per slot, 60 FPS |
| 33 | [33_flagi_globalne.md](33_flagi_globalne.md) | flagi 0x800AA088 i 0x800A9F70: zapisy i odczyty |
| 52 | [52_struktura_menu_9F70.md](52_struktura_menu_9F70.md) | Struktura 0x800A9F70 (wybór menu = bramka D_8008A9D0) |

## 4. Bronie i obrażenia

| nr | plik | zawartość |
|---|---|---|
| 09 | [09_encje_bronie.md](09_encje_bronie.md) | Encje/bronie, spawn, funkcje aktualizujące |
| 13 | [13_bron_kod_romu.md](13_bron_kod_romu.md) | Analiza kodu broni: func_80027228, func_800372B8, broń ciągła, tabele |
| 16 | [16_model_obrazen.md](16_model_obrazen.md) | Model obrażeń i energii: typy obrażeń, tabele z ROM-u (obrażenia broni, energia zespołów), licznik eliminacji |
| 23 | [23_obrazenia_zrodla_kolizje.md](23_obrazenia_zrodla_kolizje.md) | Kto zadaje obrażenia (20 wywołań func_80042764), mapa funkcji kolizji |
| 35 | [35_bronie_mechanizm.md](35_bronie_mechanizm.md) | bronie a 60 FPS: mechanizm klatek, skan skutków ubocznych handlerów, Thunder Bomb |
| 36 | [36_tabela_spawnu_broni.md](36_tabela_spawnu_broni.md) | zweryfikowana tabela spawnu broni (typ → handler) + korekta doc 13 |
| 37 | [37_bronie_energy_sphere.md](37_bronie_energy_sphere.md) | Energy Sphere: handler, naładowanie → typy obrażeń 23/24/25, 60 FPS |
| 38 | [38_bronie_pociski_namierzajace_start.md](38_bronie_pociski_namierzajace_start.md) | Missiles/Shield Raider/typy 13,30: wspólny start `func_800396B4`, sloty, opóźnienie AI |
| 39 | [39_bronie_lot_pociskow.md](39_bronie_lot_pociskow.md) | lot i trafienie pocisków namierzających (`func_80038AD8`), 60 FPS |
| 40 | [40_bronie_rockets.md](40_bronie_rockets.md) | Rockets: start `8003BC14`, lot `80041B90`, 60 FPS |
| 41 | [41_bronie_miny_thunder_bomb.md](41_bronie_miny_thunder_bomb.md) | Mines i Thunder Bomb + zasada: zdarzenia jednorazowe na klatce pomijanej |
| 42 | [42_bronie_quake.md](42_bronie_quake.md) | Quake: start i lot fali, werdykt OK |
| 43 | [43_bronie_minigun.md](43_bronie_minigun.md) | Mini Gun: etap 2, start pocisku (licznik parzystości), lot; werdykt OK |
| 44 | [44_bronie_snare_stealth_shield.md](44_bronie_snare_stealth_shield.md) | Power Snare, Stealth, Shield: start/lot, werdykty |
| 45 | [45_bronie_shield_handler.md](45_bronie_shield_handler.md) | Handler Shield, typy obrażeń 8003FE70 (0x16, 0x13) |
| 46 | [46_bronie_shield_60fps.md](46_bronie_shield_60fps.md) | Shield: korekta adresów, błysk po trafieniu gaśnie 2× szybciej (60 FPS) |
| 47 | [47_bronie_skan_zapisow.md](47_bronie_skan_zapisow.md) | Skan zapisów broni poza cofanymi zakresami (tabela) |
| 48 | [48_bronie_epak_autopilot_turbo.md](48_bronie_epak_autopilot_turbo.md) | E-Pak, AutoPilot, Turbo (bronie bez encji) |
| 49 | [49_bronie_typy_pomocnicze.md](49_bronie_typy_pomocnicze.md) | Typy 10/11/21/26–30, Shield Raider, Energy Sphere etap 2 |
| 50 | [50_bronie_podsumowanie.md](50_bronie_podsumowanie.md) | Podsumowanie werdyktów wszystkich broni |
| 53 | [53_typy_obrazen.md](53_typy_obrazen.md) | Tabela typów obrażeń (wartości z ROM), korekta typu 21/22 |
| 54 | [54_obrazenia_przeplyw.md](54_obrazenia_przeplyw.md) | Przepływ func_80042764: ochrona, ×2, Shield Raider, eliminacja |
| 55 | [55_energia_statkow.md](55_energia_statkow.md) | Maks. energia statków (550/660/750/1000/330, AI ×0,5, 2–4P +25%), flagi cheatów |
| 56 | [56_obrazenia_eliminacja.md](56_obrazenia_eliminacja.md) | Eliminacja, licznik 0x800A9EC0, ostrzeżenie 75% energii |
| 57 | [57_tablica_eliminacji.md](57_tablica_eliminacji.md) | Tablica 0x800A9EC0 (stan eliminacji 15 statków), ryzyko 60 FPS |
| 80 | [80_missiles_rear_lock.md](80_missiles_rear_lock.md) | Missiles: tylne namierzanie („Rear Lock") – jak działa i jak go użyć |
| 81 | [81_rear_lock_c_prawo_celownik.md](81_rear_lock_c_prawo_celownik.md) | Rear Lock przez C-prawo + celownik Missiles za statkiem z tyłu (haki) |

## 5. Tor, teren i rysowanie

| nr | plik | zawartość |
|---|---|---|
| 07 | [07_budowa_toru.md](07_budowa_toru.md) | Budowa toru, warianty 1P/MP w WAD |
| 62 | [62_scene_prm_model_dl.md](62_scene_prm_model_dl.md) | Scene.c: LoadPrm, AdvancePoly, alokator sterty, budowa DL modelu |
| 77 | [77_diagnostyka_rysowania.md](77_diagnostyka_rysowania.md) | Limity bufora ramki i zabezpieczenie zasięgu rysowania |
| 78 | [78_teren_i_obiekty_wokol_toru.md](78_teren_i_obiekty_wokol_toru.md) | Teren/scenografia wokół toru: listy obiektów sekcji i promienie widoczności |
| 28 | [28_czasteczki_i_dzwiek_mapa.md](28_czasteczki_i_dzwiek_mapa.md) | Mapa funkcji cząsteczek/efektów i audio (call-graf, bez analizy treści) |
| 60 | [60_czastki_pule.md](60_czastki_pule.md) | Cząsteczki: pule, emisja, wpływ 60 FPS |

## 6. Kamera, wejście i dodatki portu (launcher, cheaty, 60 FPS)

| nr | plik | zawartość |
|---|---|---|
| 14 | [14_cheaty_launcher_kamera.md](14_cheaty_launcher_kamera.md) | Kody z launchera (cheats.txt, hooki), opcje zapisu, język/czcionka launchera, analiza wolnej kamery |
| 79 | [79_kamera_wsteczna.md](79_kamera_wsteczna.md) | Kamera wsteczna (C-prawo/R1, gracze 1–4), widok z kokpitu, ukrywanie własnego statku i poświaty silnika |
| 10 | [10_zapis_menu_hud.md](10_zapis_menu_hud.md) | Menu, HUD, zapis |

## 7. Dźwięk i tekst

| nr | plik | zawartość |
|---|---|---|
| 32 | [32_dzwiek.md](32_dzwiek.md) | `PlaySfx`, klucz anty-duplikat, ID dźwięków wg funkcji |
| 51 | [51_audio_glosy.md](51_audio_glosy.md) | API głosów audio; podwójne zatrzymanie bezpieczne |
| 59 | [59_audio_alokacja_glosow.md](59_audio_alokacja_glosow.md) | Audio: alokacja głosów, priorytety, globalne wskaźniki |
| 66 | [66_tekst_czcionka.md](66_tekst_czcionka.md) | DrawText: algorytm, mapowanie znaków, font 56 glifów (A–Z, 0–9, interpunkcja) |

## 8. Pliki, formaty i kompresja ROM

| nr | plik | zawartość |
|---|---|---|
| 63 | [63_napisy_i_nazwy_plikow.md](63_napisy_i_nazwy_plikow.md) | Napisy z ROM → oryginalne nazwy plików .c i funkcje |
| 67 | [67_kompresja_danych_lzss.md](67_kompresja_danych_lzss.md) | Dekompresor LZSS (okno 8 KB, 13/4 bity), zastosowania |
| 68 | [68_format_plikow_rom_wad.md](68_format_plikow_rom_wad.md) | Tablica plików ROM (63 pliki od 0x3CDF10), WadOpen, format WAD |
| 69 | [69_format_cmp_tim.md](69_format_cmp_tim.md) | Formaty .cmp (LZSS, sekcje) i .tim (PSX TIM), zweryfikowane na ROM |
| 70 | [70_kto_otwiera_pliki_wad.md](70_kto_otwiera_pliki_wad.md) | Które funkcje otwierają które pliki ROM/WAD; tabela torów |
| 72 | [72_tablica_plikow_i_pliki_strojenia.md](72_tablica_plikow_i_pliki_strojenia.md) | FilesInit/FileSize/FileLoad, tablica plików w RAM, pliki strojenia 59 i 60 |
| 73 | [73_pliki_cmp_poza_wad.md](73_pliki_cmp_poza_wad.md) | Pliki ROM 52/53/57/58/61/62 = bezpośrednie kontenery .cmp (zweryfikowane) |
| 74 | [74_pliki_toru_szesc_na_tor.md](74_pliki_toru_szesc_na_tor.md) | 6 plików na tor, wczytywanie pliku klasy prędkości, plik 7 |

## 9. Katalogi funkcji i pokrycie dokumentacji

| nr | plik | zawartość |
|---|---|---|
| 04 | [04_funkcje.md](04_funkcje.md) | Wszystkie 978 funkcji: parametry, zwracanie, wołane, wołające, opis |
| 05 | [05_napisy.md](05_napisy.md) | Napisy z ROM i funkcje, które ich używają |
| 61 | [61_katalog_funkcji_bez_opisu.md](61_katalog_funkcji_bez_opisu.md) | Pokrycie dokumentacji (84,2 % bajtów) + katalog 306 funkcji bez opisu |
| 64 | [64_funkcje_tabeli_A_cz1.md](64_funkcje_tabeli_A_cz1.md) | Funkcje z katalogu: 8001D540, 8001CFD0, 8000973C, 80010988 |
| 65 | [65_funkcje_tabeli_A_cz2.md](65_funkcje_tabeli_A_cz2.md) | Dynam.c (checkpointy), strefy toru, HUD init + wykaz nieczytanych |
| 71 | [71_funkcje_tabeli_A_cz3.md](71_funkcje_tabeli_A_cz3.md) | 8000F5F4, 80015694, 80014DF4, 80034B60, 8000A884, 80036504 itd. |
| 75 | [75_drobne_funkcje_tabeli_A.md](75_drobne_funkcje_tabeli_A.md) | Drobne funkcje (narzędzia, wrappery, stuby) tabeli A |
| 82 | [82_funkcje_gry_bez_opisu.md](82_funkcje_gry_bez_opisu.md) | Ostatnie 29 funkcji gry bez opisu: matematyka, drżenie kamery, najbliższy węzeł toru, menu |
| 83 | [83_funkcje_sdk_audio_pak_bez_opisu.md](83_funkcje_sdk_audio_pak_bez_opisu.md) | 170 funkcji SDK/printf/Controller Pak/audio bez opisu: rozpoznania i klastry |
| 84 | [84_grafika_tor_BuildTrackDL.md](84_grafika_tor_BuildTrackDL.md) | grafika toru: `BuildTrackDL` – wierzchołki, grupy-czworokąty, UV, kolory, G_VTX/G_TRI2 |
| 85 | [85_port_linux_steam_deck.md](85_port_linux_steam_deck.md) | port na Linuksa i Steam Decka: stan, różnice względem Windows, pady, błąd `fix_generated` w launcherze |
| 86 | [86_zawieszenie_po_wyzwaniu.md](86_zawieszenie_po_wyzwaniu.md) | streszczenie zawieszenia na ekranie ładowania po wyjściu z wyzwania: **przyczyna ustalona 29.12.2026**, wykluczone tropy, model komunikatów (szczegóły i dowody w 87) |
| 87 | [87_autoload_awarie_i_zawieszenia.md](87_autoload_awarie_i_zawieszenia.md) | autoload/autosave: awarie i ryzyka zapisu (9 wariantów pliku, awaria przy złych danych, zapis nieatomowy); **mechanizm zawieszenia na ekranie ładowania** (utrata komunikatu zakończenia zadania RSP po przerwie wątku gry), test poprawki, propozycje (A wdrożona w v1.2.2: `patches/N64ModernRuntime_komunikaty.patch`) |
| 88 | [88_challenge_odblokowania.md](88_challenge_odblokowania.md) | challenge: struktury (4 zestawy × 7, medal +0x28, flagi pozycji +0x25/+0x39), reguły odblokowania z kodu gry, kod „Odblokuj wszystkie challenge” bez medali (test w chmurze) |
| 89 | [89_watchdog_f12_zapis_karty.md](89_watchdog_f12_zapis_karty.md) | v1.2.2: watchdog zawieszeń także na Linuksie, wyzwalacz „scheduler trzyma zadanie RSP/RDP > 8 s”, stan schedulera w `hang_log.txt`, limit 512 KB, zapis karty pamięci w tle (118 zapisów → 2), porządki; testy i ograniczenia |
| 90 | [90_sterta_super_combo_2.md](90_sterta_super_combo_2.md) | v1.3: brak miejsca na stercie w Super Combo Challenge 2 (Sokana) – assert „Out of mem: memBase”, przeniesienie sterty wyścigu do 0x80400000 (2 MB) |
| 91 | [91_plomien_silnikow_si.md](91_plomien_silnikow_si.md) | Błysk silnika statków SI: jak gra go rysuje (analiza) + v1.3: suwak „Zasięg rysowania statków" (max = zawsze) i błysk zawsze w pełnej jakości |
| 92 | [92_licznik_fps_predkosci.md](92_licznik_fps_predkosci.md) | v1.3: licznik FPS i prędkości statku na ekranie (czcionka gry w HUD-zie, brak wpływu na grę, położenie metx/mety); **w v1.4 licznik prędkości usunięty**, licznik FPS został (doc 99 §3, doc 100 §5) |
| 93 | [93_limit_fps_logika_w_czasie_rzeczywistym.md](93_limit_fps_logika_w_czasie_rzeczywistym.md) | Limit FPS 35–360 i bez limitu (suwak), V-Sync, logika 30 Hz w czasie rzeczywistym z interpolacją, łatka N64ModernRuntime_fps |
| 94 | [94_miganie_i_dzwiek_przy_innym_fps.md](94_miganie_i_dzwiek_przy_innym_fps.md) | Przyczyny migania obrazu (RT64 SkipBuffering) i za szybkiego dźwięku przy VI ≠ 60 Hz, poprawki, pomiary |
| 95 | [95_rozdzielczosc_i_fps_poza_wyscigiem.md](95_rozdzielczosc_i_fps_poza_wyscigiem.md) | Opcja Rozdzielczość (natywna, natywna x2, stałe), dolny limit 35 FPS, dlaczego poza wyścigiem jest 30 FPS |
| 96 | [96_wydajnosc_waskie_gardlo.md](96_wydajnosc_waskie_gardlo.md) | Analiza wydajności: kod gry nie jest wąskim gardłem, aktywne czekanie harmonogramu, narzut RT64 na 7 zadań rysowania/klatkę, propozycje usprawnień |
| 97 | [97_audyt_zaleznosci_od_fps.md](97_audyt_zaleznosci_od_fps.md) | Audyt zależności od FPS: statki/AI/bronie/timery identyczne przy 35–bez limitu; znaleziony błąd: dźwięki z klatek pomijanych (propozycja poprawki) |
| 99 | [99_tryb_wieloosobowy_i_zasieg_obiektow.md](99_tryb_wieloosobowy_i_zasieg_obiektow.md) | Audyt opcji pod 2–4 graczy (energia, bronie, liczniki, zasięg scenerii), większy bufor listy obiektów i straznik puli macierzy, skrócone opisy launchera |
| 100 | [100_okna_graczy_na_caly_ekran.md](100_okna_graczy_na_caly_ekran.md) | Okna graczy na cały ekran (stałe, bez opcji w launcherze), HUD wyśrodkowany w oknie (patch RT64): tablica viewportów w ROM-ie, nowe prostokąty okien 2–4P, wąskie czarne odstępy; wycofane „Pełne tory w MP” i licznik prędkości |
| 101 | [101_wydanie_1_4_przeglad_i_paczki.md](101_wydanie_1_4_przeglad_i_paczki.md) | Wydanie v1.4: przegląd kodu (ostrzeżenia, wyścig danych VI, warunek pauzy RT64), ustalenia z porządkowania (nieaktualny toml, rozjazd docs), logika patchy, składanie i test paczek |
| 102 | [102_raport_pokrycia_funkcji.md](102_raport_pokrycia_funkcji.md) | Generowany raport pokrycia dokumentacji funkcji (ile funkcji ma opis [V]/[I], ile tylko dane automatyczne), lista funkcji gry do dokończenia; skrypt `tools/coverage.py` |

## Dane maszynowe i narzędzia
| plik | zawartość |
|---|---|
| [03_zmienne.md](03_zmienne.md) | wszystkie 2267 zmiennych globalnych: typ, liczba odczytów/zapisów, kto czyta i zapisuje |
| [README_rom_mapa.md](README_rom_mapa.md) | mapa ROM-u |
| `names_suggested.txt` | sugerowane nazwy symboli (niezastosowane w `symbol_addrs.txt`) |
| `tools/` | skrypty do ponownego wygenerowania / rozszerzania danych |

Pseudo-kod funkcji, `db.json` i `docs_wipeout64.zip` są pochodne od ROM-u i nie są publikowane w repozytorium.

## Poziomy pewności
- **V** – przeczytałem kod funkcji i opis wynika z niego.
- **I** – wywnioskowane z napisów, grafu wywołań i zmiennych (prawdopodobne, niezweryfikowane).
- brak oznaczenia – tylko dane automatyczne (parametry, zwrot, wołane, zmienne).

## Zakres (szczerze)
Dla wszystkich 982 funkcji (978 w tabeli `04_funkcje.md`) i 2267 zmiennych są dane automatyczne i pseudo-kod. **Aktualny, generowany raport pokrycia: [102_raport_pokrycia_funkcji.md](102_raport_pokrycia_funkcji.md)** (skrypt `tools/coverage.py`). Stan na 31.12.2026: w kodzie gry (607 funkcji) 43 mają w tabeli 04 opis [V] (odczytany z kodu), 42 opis [I] (wniosek), 461 są wymienione w dokumentach analizy (bez znacznika w 04; status [V]/[I]/[?] trzeba sprawdzić w danym doc), a 61 ma tylko dane automatyczne; w obszarze SDK/audio/pak i funkcjach libultra (375) 254 mają tylko dane automatyczne. Analizy docs 58 (zachowanie statku) i 84 (`BuildTrackDL`) są niedokończone. Opisy poziomów to miara dokumentacji, nie dowód poprawności.

Parametry bywają przybliżone (heurystyka: rejestr a0..a3 czytany przed zapisem). Zwrot `T` = funkcja ustawia v0 przed powrotem.
