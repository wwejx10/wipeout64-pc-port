# 86. Zawieszenie na ekranie ładowania po wyjściu z wyzwania (Windows i Linux): streszczenie

Legenda: [V] = sprawdzone w kodzie, w pamięci procesu lub w teście, [I] = wniosek, [?] = nieustalone, [N] = nietestowane.

Zgłoszenie użytkownika (28.12.2026): czasami po wyjściu z wyzwania gra zawiesza się na ekranie ładowania; po ponownym uruchomieniu zapis jest zapisany. Windows i Linux.
Ten dokument jest streszczeniem. Dowody, testy i przebieg zdarzeń: `87_autoload_awarie_i_zawieszenia.md` §8–§10. Diagnostyka dodana w v1.2.2: `89_watchdog_f12_zapis_karty.md`.

## 1. Wynik (29.12.2026)

- [V] Przyczyna: **utrata komunikatu zakończenia zadania RSP (0x29B) w warstwie komunikatów runtime** (`ultramodern/src/mesgqueue.cpp`). Gdy wątek gry przez ok. 140 ms nie wywoła żadnej funkcji systemu, zalegające komunikaty VI wypełniają 8-miejscową kolejkę przerwań schedulera gry (0x800CBBD0), a komunikat zakończenia zostaje po cichu odrzucony. `curRSPTask` (0x800CBE04) zostaje ustawione na zadanie audio na zawsze, scheduler nie startuje zadań graficznych i GameThread nie dostaje tokenów klatek. Wątki VI, grafiki i główny działają dalej.
- [V] Zawieszenie odtworzono samoczynnie (pętla NEXT CHALLENGE) i wymuszono (przerwa wątku gry po starcie zadania audio; próg 130/160 ms).
- [V] Naprawa (v1.2.2): `patches/N64ModernRuntime_komunikaty.patch`; komunikaty zakończenia nie są gubione, kolejność jest zachowana, odrzucane mogą być tylko komunikaty VI i AI. Z poprawką: 0 zawieszeń w pętlach NEXT CHALLENGE (doc 87 §9).
- [N] Nie mamy zrzutu pamięci zawieszenia z komputera użytkownika; zgodność z jego `hang_log.txt` dotyczy sygnatury wątków (doc 87 §8.6).

## 2. Co wykluczono

- [V] Autoload i autosave nie są przyczyną (doc 87 §7). Zapis po wyścigu (`w64_race_exit`) kończy się przed zawieszeniem, więc po zawieszeniu zapis jest na dysku.
- [V] Wyścig danych między wątkami gry: model wątków N64 w runtime jest kooperacyjny (jeden wątek gry naraz, przełączanie tylko w wywołaniach libultra). Współbieżne są tylko wątki spoza gry: VI, grafika (RT64), zadania SP, audio, główny (SDL).
- [V] `main.cpp` nie sięga do pamięci gry z wątku głównego. Nasze haki w wyścigu (stała klatki `D_80003CA8` 0,0165 s / 0,034 s) działają w wątku gry i nie mogą zablokować schedulera.

## 3. Model komunikatów (potrzebny do zrozumienia przyczyny) [V]

- Wątki spoza gry (VI, SP, DP, AI, SI) wkładają komunikaty do kolejki `external_messages`. Do kolejki gry trafiają dopiero, gdy jakiś wątek gry wywoła `osSendMesg`/`osRecvMesg` albo pętla bezczynności (`yield_self_1ms`, 1 ms) je odbierze. Dostarczanie jest nieblokujące; przy pełnej kolejce docelowej dawny kod odrzucał komunikat po cichu.
- Kolejka schedulera gry 0x800CBB68 ma 24 miejsca, GameThread czeka na token klatki w kolejce 0x800C31D8. Pełny opis wątków i kolejek gry: doc 87 §8.1.

## 4. Błędne tropy z 28.12 (skorygowane)

1. Zatrzymanie w teście bez grafiki w stanie `menu=28` było oknem „Rumble Pak: CONTINUE”, które czeka na A gracza, a nie zawieszeniem. Prawdziwe zawieszenie to stojący licznik klatek GameThreadu.
2. Odrzucone przy rozruchu komunikaty VI (ok. 72) są nieszkodliwe; przyczyną jest odrzucenie komunikatu zakończenia zadania, nie sam fakt odrzucania.
3. Hipoteza wyścigu w `update_vi()` i hipoteza „zakleszczenia schedulera przy pacingu klatek” były błędne: scheduler i wątki działają, brakuje jednego komunikatu zakończenia.
4. Zrzuty `hang_log.txt` z 28.12 (F12) pokazują stan zgodny z tym mechanizmem: wątki gry w `osRecvMesg`, wątek bezczynności w `yield_self_1ms`. Same stosy nie wskazywały, na której kolejce kto czeka, dlatego od v1.2.2 zrzut zawiera stan schedulera (doc 89).

## 5. Czego nie ustalono [?]

- Źródła przerwy wątku gry na komputerze użytkownika (ładowanie, zapis, antywirus lub synchronizacja folderu, obciążenie). Od v1.2.2 zapis karty nie jest już wykonywany w wątku gry (doc 89).
- Wpływu prawdziwego renderera na częstość zawieszeń.
