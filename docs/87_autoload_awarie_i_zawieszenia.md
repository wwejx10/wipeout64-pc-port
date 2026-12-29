# 87. Autoload i autosave: jak mogą doprowadzić do zawieszenia lub awarii (analiza 29.12.2026)

Legenda: [V] = sprawdzone w kodzie, w pamięci procesu lub w teście, [I] = wniosek, [?] = nieustalone, [N] = nietestowane, [Z] = źródło zewnętrzne.
Zadanie (29.12.2026, 13:20): przeanalizować działanie autoload i ustalić, jak może doprowadzić do zawieszenia gry (ekran ładowania, który się nie kończy), crasha i podobnych skutków.
Do czasu analizy kod w repozytorium nie był zmieniany; po analizie, na zgodę użytkownika (29.12.2026, 15:42), wdrożono poprawkę A z §10, a w v1.2.2 także część B (zapis karty w tle), D i E (doc 89). **Opisy stanu sprzed v1.2.2 (zapis synchroniczny, 118 przepisań, pusty stub F12 na Linuksie) są oznaczone „do v1.2.1”.** Wszystkie testy wykonano na kopii roboczej w chmurze (Linux x86_64, renderer pusty, bot wciskający przyciski), poza repozytorium.

## 1. Wynik w skrócie

1. [V] Sam autoload nie może zawiesić gry. Wykonuje się raz na proces, w jednym wywołaniu, bez pętli bez ograniczenia i bez oczekiwania na cokolwiek poza stałym opóźnieniem 0,8 s. Pętle są ograniczone stałymi (16 wpisów katalogu, 16 stron, 0x560 bajtów). Sprawdzono dziewięć wariantów pliku zapisu (§4): żaden nie zawiesił gry.
2. [V] Autoload i natywna ścieżka gry **nie sprawdzają zawartości zapisu** (brak sumy kontrolnej, brak sprawdzenia zakresów). Wadliwy plik z poprawnym nagłówkiem Controller Paka potrafi zakończyć grę awarią (SIGSEGV) na ekranie głównym menu (§5). Awaria występuje także przy wyłączonym autoload, więc nie jest to błąd samego haka.
3. [V] Zapis pliku `wipeout64_pak.bin` jest nieatomowy (`fopen("wb")` obcina plik przed zapisem), wykonywany synchronicznie w wątku gry i zależny od katalogu roboczego. Obcięty plik jest przy następnym uruchomieniu traktowany jak pusty, a pierwszy autozapis tworzy wtedy nowy, pusty zapis: **postęp zostaje utracony** (§6).
4. [V] Plik niepusty, ale z błędnym nagłówkiem (np. dane losowe), wyłącza autozapis po cichu: gra działa, ale nic się nie zapisuje (§6).
5. [V] **Zawieszenie na ekranie ładowania zostało odtworzone (samoczynnie i wymuszone) i jego przyczyna jest ustalona. To nie jest autoload ani autosave** (§8). Przyczyna leży w warstwie komunikatów runtime (`ultramodern`, `mesgqueue.cpp`): gdy wątek gry przez ok. 140 ms nie wywoła żadnej funkcji systemu (długie ładowanie, zapis pliku, obciążenie systemu), zalegające komunikaty VI (60/s) wypełniają 8-miejscową kolejkę przerwań schedulera gry, a komunikat zakończenia zadania RSP (0x29B) zostaje **po cichu odrzucony**. Scheduler gry liczy ten komunikat dokładnie raz, więc uznaje RSP za wiecznie zajęte, nie startuje następnych zadań i GameThread nie dostaje już komunikatów klatki.
6. [V] Zrzut wątków takiego zamrożonego procesu ma tę samą sygnaturę co `hang_log.txt` z Windows (wszystkie wątki gry w `osRecvMesg`, wątek bezczynności w `yield_self_1ms`, wątki VI, grafiki i zadań SP działają), więc [I] to ta sama klasa zawieszenia, którą widzi użytkownik. Zrzutu pamięci zawieszenia użytkownika nie mamy [N].
7. [V] Poprawka w kopii chmurowej (łatka do `mesgqueue.cpp` i `events.cpp` w N64ModernRuntime: komunikaty zakończenia nie są gubione, kolejność przywrócona) usuwa zawieszenie w testach wymuszonych i okresowych, a bez niej te same testy zawieszają grę (§9). **Poprawka jest wdrożona w v1.2.2** (`patches/N64ModernRuntime_komunikaty.patch`, §10 A).

## 2. Jak to działa

### 2.1 Autoload (hak)

- [V] `gen_toml.py` (`AUTOLOAD_HOOKS`, linia 129) wstawia na wejściu 10 funkcji stanów menu hak `w64_autoload`: `8005BFE8, 8005C770, 8005960C, 80052B3C, 80052334, 800522A0, 800518DC, 80050F10, 80050CD0, 80050A6C`. Dyspozytor `func_8005B2D4` nie jest wywoływany na ekranie tytułowym i w menu, dlatego haki siedzą na funkcjach stanów.
- [V] Wykonuje się raz na proces (`done`). Wyzwalacz: poprzedni stan `D_8009238C` = 0, bieżący = 1 i `D_800923C9 == 0` (rozruch skończony). Po wyzwoleniu ustawia `w64_input_block_until_ms` na wyzwolenie + 800 + 1500 ms (wejście zablokowane), a po 800 ms robi wczytanie. Blokadę zwalnia zawsze (`Unblock` w destruktorze).
- [V] Czyta `wipeout64_pak.bin` (32 KB, raz, `g_pak_loaded`). Gdy `fread` nie zwróci 32768 bajtów, **cała pamięć paka jest zerowana** (plik traktowany jak pusty).
- [V] Szuka notatki gry wśród 16 wpisów katalogu (od 0x300, po 32 B): kod gry, firma, nazwa (16 B) i rozszerzenie (4 B). Brak notatki: `w64_load_result = 2`.
- [V] Czyta łańcuch stron wg tabeli i-węzłów (strona 1): strony 5..127, najwyżej 16 stron po 256 B, razem 0x560 B do bufora `D_800C5118`. Za krótki łańcuch: `w64_load_result = 3` (autozapis wyłączony). Inaczej wywołuje `func_80059F44`, `func_80059D38`, `func_80059D64`, `func_8005A0F8` na kopii kontekstu (r29 − 0x80) i ustawia `w64_load_result = 1`.
- [V] Zmierzone: pierwszy stan 1 po ok. 2,1 s od startu, zastosowanie danych po ok. 2,9 s.
- [V] Funkcje stosujące dane działają na stałych przesunięciach, a ich pętle mają stałe ograniczenia. Funkcje serializujące (`func_80059BDC`, `func_80059990`, `func_800599BC`, `func_80059BF0`) są czyste (tylko czytają stan gry i piszą do bufora).

### 2.2 Natywny rozruch a ręczne LOAD (korekta doc 14 §14)

- [V] Natywny rozruch: `func_8005B2D4` → `func_8005A45C` → `func_8005A314(1,1,1,0)`. Czwarty argument 0 oznacza, że wczytywane są 3 z 4 sekcji (`func_8005A0F8` nie jest stosowana). Wariant `(1,1,1,1)` występuje tylko przy ręcznym LOAD z menu (`func_80057528`, adres 0x80057FD8). Doc 14 §14 podawał `(1,1,1,1)` dla rozruchu; poprawiono 29.12.2026.
- [V] `func_8005A314` czyta 0x560 B (`func_8008562C`, `osPfsReadWriteFile`) do `0x800C5118` i **przy powodzeniu stosuje sekcje bez sumy kontrolnej i bez sprawdzenia zakresów**. `func_8005AC14` jest tylko funkcją rysującą komunikaty (napisy „…DAMAGED”), nie walidatorem danych (doc 14 §14 nazywał ją „walidacją”; poprawiono 29.12.2026).

### 2.3 Autosave (`w64_race_exit`)

[do v1.2.1 dla zapisu pliku: od v1.2.2 `w64_pak_save` tylko oznacza kartę jako zmienioną, a plik zapisuje wątek w tle co 250 ms oraz przy zamknięciu gry (doc 89 §1); ścieżka i logika autosave bez zmian]

- [V] Haki: wejście w potwierdzenie menu wyników (0x8006DA94) oraz menu pauzy (0x8006E62C / 0x8006E734, kursor 2). Wymaga opcji `autosave` i `w64_load_result` równego 1 lub 2.
- [V] Jeśli `!w64_pak_id_ok()` (blok ID niepoprawny): pak pusty (pierwsze 0x800 B zerowe) jest formatowany (`w64_pak_format`); pak niepusty powoduje **ciche wyjście bez zapisu**.
- [V] Serializuje dane (czyste funkcje) do `D_800C5118`, znajduje lub zakłada notatkę bezpośrednio w `g_pak` i zapisuje plik (`w64_pak_save`) tylko wtedy, gdy dane różnią się od zapisanych.
- [V] `w64_autosave` (ścieżka przez SI) jest martwym kodem: `w64_save_pending` nigdy nie jest ustawiany na prawdę.
- [V] Zapis działa w wątku gry, **synchronicznie**: `fopen("wipeout64_pak.bin","wb")`, `fwrite` 32 KB, `fclose`, ścieżka względna (zależna od katalogu roboczego procesu; `main.cpp` nie robi `chdir`).

### 2.4 Zapis pliku przy każdym zapisie 32 B (stan do v1.2.1)

[v1.2.2: 118 przepisań pliku przy starcie sprowadzono do 2 (test w chmurze z zapisem użytkownika); opis poniżej dotyczy wersji do 1.2.1]

- [V] `w64_pak_save()` jest wołane także z `w64_pif_process` przy **każdym** 32-bajtowym zapisie na pak (komenda 0x03, kanał 0, adres < 0x8000). Przy starcie z pakiem użytkownika daje to **118 pełnych przepisań pliku** w ciągu rozruchu, z tymi samymi danymi (każde 100–1400 µs na Linuksie, mierzone w teście).

### 2.5 Kursor menu wyników (korekta nazw)

- [V] Menu wyników `func_8006CDB0`, kursor to półsłowo `0x8008A998`. Według kodu rysowania i napisów w ROM (0x800040C0/D4 „REPLAY CHALLENGE”/„REPLAY RACE”, 0x800040E0 „NEXT CHALLENGE”, 0x8000408C „GO TO MENU”): kursor 0 = górna linia (REPLAY), **kursor 2 = środkowa linia NEXT CHALLENGE**, **kursor 1 = dolna linia GO TO MENU**. W wariancie trójpozycyjnym: DÓŁ 0→2→1, GÓRA 1→2→0.
- [V] Obsługa A (0x8006DA94): kursor 0 → `0x800AA0A8 = 1` (powtórka); kursor 1 → `gameType (0x800AA024) = 0x63`, `0x8008A986 = 3`, `0x800AA038 = 2` (GO TO MENU); kursor 2 → `0x8008A986 = 3`, `0x800AA038 = 2`, `D_8009238C = 9..12` (NEXT CHALLENGE: stan gry 1 → 4, przeładowanie frontendu ze stroną wyzwania, a nie bezpośrednio wyścig).
- [V] Komentarze w `gen_toml.py` („0 = REPLAY CHALLENGE, 1 = NEXT CHALLENGE, 2 = GO TO MENU”) i w `libultra_stubs.cpp` (nad `w64_race_exit`) mają nazwy 1 i 2 zamienione. Funkcjonalnie bez skutku (hak zapisuje dla obu kursorów 1 i 2), ale myli przy diagnozie. **Komentarze poprawiono w v1.2.2.**

## 3. Metoda testów

- Kopia robocza silnika w chmurze (Linux x86_64, 2 rdzenie, bez GPU): renderer pusty, brak dźwięku, bot wciskający przyciski (`START`, `A`, drążek) przez ten sam kanał, co pad. Oprogramowanie testowe działa tylko z `W64_HEADLESS=1`, nie jest częścią repozytorium ani żadnej paczki.
- Pliki użytkownika (ROM, jego `wipeout64_pak.bin`) były w chmurze tylko na potrzeby testów; nie wolno ich publikować.
- Monitor w procesie zapisuje co 2 s stan (`menu`, `gs`, `800923A8`, `w64_load_result`, licznik klatek GameThreadu `fr`, wolna sterta, licznik zapisów paka) i wykrywa zamrożenie: GameThread nie odbiera klatek od 8 s (`ZAMROZENIE`).
- Pętla „wyścig, wyjście”: START, A×4, A (pytanie o Rumble Pak), autopilot (kody użytkownika: 1 okrążenie, 150% prędkości), po wyścigu wybór pozycji menu wyników, wczytywanie, od nowa.
- Uwaga o błędzie interpretacji z 28.12: zatrzymanie headless w stanie `menu=28` było oknem „PLEASE WAIT / Rumble Pak: CONTINUE”, które czeka na A gracza, a nie zawieszeniem (doc 86, korekta). Ten stan wygląda w monitorze jak brak aktywności gry (licznik `act` stoi), ale licznik klatek GameThreadu `fr` rośnie; prawdziwe zawieszenie to stojący `fr`.

## 4. Wyniki: warianty pliku zapisu

Pętla: 4 cykle wyjścia (pauza, ABORT/QUIT), po 0 zamrożeń w każdym wariancie, kod wyjścia 0 (poza wariantem „dane losowe”).

| Wariant pliku | `800923A8` | `w64_load_result` | zapisów `w64_pak_save` | Skutek |
| --- | --- | --- | --- | --- |
| zapis użytkownika (poprawny) | 0 | 1 | 118 (wszystkie przy starcie, te same dane) | bez zmian |
| brak pliku | 1 | 2 | 2 | powstaje poprawny nowy pak |
| plik 32 KB zer | 1 | 2 | 2 | powstaje poprawny nowy pak |
| plik obcięty do 10 000 B | 1 | 2 | 2 | formatowany nowy pak, **postęp użytkownika utracony** (zapis końcowy różni się od oryginału w 160 z 1376 bajtów) |
| 32 KB danych losowych | 1 | 2 | 0 | plik nietknięty, **autozapis po cichu nie zapisuje** |
| 32 KB bajtów 0xFF | 1 | 2 | 0 | jak wyżej |
| poprawny nagłówek, dane stron zerowe | 0 | 1 | 119 | bez zawieszenia |
| poprawny nagłówek, usunięte notatki | 0 | 2 | 79 | notatka zakładana przy zapisie |
| poprawny nagłówek, dane stron losowe | (n/d) | (n/d) | (n/d) | **awaria SIGSEGV przy starcie (kod 139)**, §5 |

## 5. Awaria przy nieprawidłowych danych zapisu

- [V] Przy poprawnym ID, i-węzłach i notatce, ale losowych danych stron: SIGSEGV w `func_80073718 + 0xE4` ← `func_80008E5C` ← `func_8005B2D4` ← `func_8004A1EC`, w menu głównym (ok. 2,1 s). Adres błędu to `rdram + 0x80000004` (null + 4).
- [V] Mechanizm: bajt 2 bufora zapisu → `D_80092A14` (`func_80059D38`) → `D_800C5B8C` (struktura 0x800C5B20 + 0x6C, `func_8005D6F0`) → `func_80008E5C` (wybór tła ekranu tytułowego; gdy wartość ≠ 8, używa jej jako indeksu) → tabela przy 0x800986F0 przez `func_80009128(idx)` → `func_80073718(deskryptor)` czyta tablice spod wskaźników z deskryptora. Dopuszczalny zakres 0..9 (9 = specjalny, w zapisie użytkownika jest 0x08). Indeks spoza zakresu daje wskaźnik zerowy.
- [V] Test z łatką jednego bajtu w zapisie użytkownika (bajt 2 bufora): 0x00, 0x08, 0x09 działają; 0x0A, 0x40, 0x5F, 0xFF kończą się SIGSEGV. Wynik identyczny przy włączonym i wyłączonym autoload (natywna ścieżka gry stosuje dane tak samo).
- [?] Czy inne bajty zapisu mają podobny wpływ: nie badano pól po kolei. Wniosek [I]: skoro nic nie weryfikuje danych, każde pole używane jako indeks lub wskaźnik jest potencjalnym źródłem awarii.
- [V] To nie jest zawieszenie zgłoszone przez użytkownika: jego plik jest poprawny, a awaria występuje na starcie, nie po wyścigu.

## 6. Ryzyka zapisu (stan do v1.2.1; od v1.2.2 zapis idzie w tle, nieatomowość i brak kopii pozostają, plan: 1.2.3)

- [V] **Nieatomowość.** `fopen("wb")` obcina plik, potem `fwrite`. Przerwanie procesu (zamknięcie okna, awaria, zasilanie, kopia w tle) między obcięciem a końcem zapisu zostawia plik krótszy niż 32 KB lub pusty.
- [V] **Skutek krótkiego pliku.** Odczyt `fread != 32768` zeruje cały pak (traktowany jak pusty), więc `w64_pak_format` + pierwszy autozapis tworzą nowy, pusty zapis. Nie ma kopii zapasowej: postęp ginie (wariant „plik obcięty” w §4).
- [V] **Wiele zapisów przy starcie** (118 przepisań w rozruchu z pakiem użytkownika, §2.4) zwiększa okno takiej utraty i obciąża dysk. [I] Katalog synchronizowany (np. chmura) lub antywirus skanujący plik mogą każdy zapis wydłużać; czy tak jest na komputerze użytkownika, nie wiadomo [?] (nie sprawdzano ustawień jego folderu ani antywirusa).
- [V] **Cicha blokada autozapisu** przy pliku niepustym o błędnym nagłówku: użytkownik nie dostaje żadnej informacji, że zapis nie działa.
- [V] **Synchroniczny zapis w wątku gry** (autozapis przy wyjściu z wyścigu) wstrzymuje wszystkie wątki gry na czas operacji dyskowej; w tym czasie wątki spoza gry (VI, grafika, audio) dalej produkują komunikaty, które trafiają do kolejki zewnętrznej. Na Linuksie w chmurze jeden zapis trwał 0,1–1,4 ms, więc sam w sobie jest daleko poniżej progu ok. 140 ms z §8 [V]. Na komputerze użytkownika czas zapisu nie był mierzony [N]; zapis może być jednym z możliwych źródeł długiej przerwy, ale nie jedynym (§8.5).
- [V] Ścieżka względna: zapis i odczyt zależą od katalogu roboczego procesu. Uruchomienie z innego katalogu daje „pusty” zapis i nowy plik w tym katalogu.
- [V] Cykliczne odczytywanie `w64_launcher.ini` (co 1 s w wątku gry) to dodatkowe operacje dyskowe w wątku gry (nie badane pod kątem opóźnień) [N].

## 7. Czego autoload nie zrobi (dowody)

- [V] Nie zawiesi gry: brak pętli bez ograniczeń, jedno wywołanie, ograniczenia stałymi; blokada wejścia ma limit czasu i jest zwalniana w destruktorze.
- [V] Nie bierze udziału w przejściu po wyścigu: działa raz po rozruchu (flaga `done`), wywołania po wyścigu wychodzą od razu. Zawieszenie zgłoszone przez użytkownika występuje po wyjściu z wyzwania, nie przy starcie.
- [V] Zapis jest zapisany na dysku po zawieszeniu, bo `w64_race_exit` kończy zapis zanim gra przechodzi dalej. Zawieszenie następuje PO zapisie. (Wyjaśnienie z §8: komunikat zostaje zgubiony po przerwie, która sama niczego nie psuje w zapisie.)
- [V] W plikach Windows użytkownika (`port/Wipeout64Recomp/build/`): `crash_log.txt` z 26.12 22:53, `w64_heap_diag.txt` z 28.12 18:13, `hang_log.txt` z 28.12 17:41, `input_rec.txt` z 28.12 23:52. Podczas jego wieczornych prób odtworzenia zawieszenia **nie powstał nowy log awarii ani zdarzenie osłony sterty** (według czasów modyfikacji).
- [N] Scenariusz, w którym wyzwalacz autoload nie zadziała (np. inna kolejność stanów 0 → 1) nie był testowany; skutkiem byłby brak wczytania (nie zawieszenie).

## 8. Zawieszenie na ekranie ładowania: mechanizm (zweryfikowany)

Ten rozdział opisuje przyczynę zawieszenia zgłoszonego przez użytkownika (ekran ładowania bez końca po wyjściu z wyzwania). Autoload i autosave nie biorą w nim udziału (§7). Do wyjaśnienia użyto samoczynnych zawieszeń w teście headless, zapisu zdarzeń kolejki komunikatów oraz eksperymentu wymuszonego.

### 8.1 Wątki i kolejki gry [V]

Ustalone z rekompilowanego kodu (`/tmp/asm_of.py`, listingi funkcji) i z pamięci działającego procesu (struktury `OSThread`, `OSMesgQueue`).

| rola | funkcja | id / priorytet | struktura wątku | kolejka |
| --- | --- | --- | --- | --- |
| GameThread (logika, menu, wyścig) | `func_8004A1EC` | 2 / 9 | 0x800C3010 | 0x800C31D8 (4 miejsca): tokeny klatek |
| scheduler gry (pacing, odpowiedzi) | `func_80065DC0` | 6 / 10 | 0x800CB4B8 | 0x800CBB68 (24 miejsca) |
| `__scMain` (styl Nintendo osSc) | `func_8007D094` | 4 / 13 | 0x800CBC40 | `interruptQ` 0x800CBBD0 (**8 miejsc**) |
| audio | `func_80075C28` | 3 / 12 | 0x800FB358 | 0x800FB540 (odpowiedzi zadań audio) |
| kolejka SI (kontrolery) | `func_80049950` | 4 / 8 | 0x800BABF0 | 0x8009B9D0 (SI) |
| rola nieustalona [?] | `func_800499B4` | 3 / 9 | 0x800BAA40 | 0x800BEF80 |
| bezczynność | `func_80065C38` | 5 / 0 | 0x800CB308 | (brak; `yield_self_1ms`) |

- [V] Struktura `OSSc` leży pod 0x800CBB90. Pola ważne dla zawieszenia: lista klientów 0x800CBDF0, `gfxListHead` 0x800CBDF8, `gfxListTail` 0x800CBE00, **`curRSPTask` 0x800CBE04**, **`curRDPTask` 0x800CBE08**, `frameCount` 0x800CBE0C.
- [V] Do `interruptQ` trafiają komunikaty: 0x29A (retrace VI, z wątku VI przez `osViSetEvent`), **0x29B (zakończenie zadania RSP)**, **0x29C (zakończenie zadania RDP)**, 0x29D (PRE-NMI). W runtime `events_context.vi`, `.sp` i `.dp` wskazują na tę samą kolejkę 0x800CBBD0.
- [V] `__scMain` (`func_8007D094`, listing: 0x8007D0C4–0x8007D25C) czeka na `interruptQ` i obsługuje: 0x29A → `func_8007CF14` (retrace); **0x29B → zerowanie `curRSPTask` (0x8007D128), 0x29C → zerowanie `curRDPTask` (0x8007D1F4)**, potem `func_8007CE64` (zakończenie zadania). Następnie wylicza dostępność RCP `availRCP = ((curRSPTask == 0) << 1) | (curRDPTask == 0)` (0x8007D1A0–0x8007D1BC, 0x8007D210–0x8007D22C) i woła `__scSchedule` (`func_8007CC80`), a gdy ta przydzieli zadanie, `__scExec` (`func_8007CBE0`), który uruchamia zadanie (`osSpTaskLoad`/`StartGo`) i **ustawia `curRSPTask`/`curRDPTask`** (0x8007CC2C, 0x8007CC30). Zapisy zerujące te pola znaleziono tylko w obsłudze 0x29B i 0x29C. Gdy `curRSPTask` jest niezerowe, `availRCP` nie ma bitu RSP i `__scSchedule` nie wyda żadnego zadania RSP.
- [V] Zadanie graficzne (typ 1) niesie `msgQ` = 0x800CBB68. Po zakończeniu scheduler gry dostaje komunikat typu 2, czeka (pętla na `osGetTime`, stała `D_80003CA8`) i wysyła **token klatki** (`(s5<<2)|1`) do GameThreadu na kolejkę 0x800C31D8. Bez tokenu GameThread nie dostaje następnej klatki.
- [V] Zadanie audio (typ 2, stan 2) ma `msgQ` 0x800FB540 i też przechodzi przez `curRSPTask`: dopóki jego 0x29B nie zostanie przetworzony, scheduler nie wystartuje żadnego innego zadania RSP (w tym graficznych).

### 8.2 Droga komunikatów z wątków spoza gry [V]

- [V] Wątek VI, wątek grafiki (`sp_complete()` przy odebraniu zadania graficznego, potem `dp_complete()` po `send_dl`) i wątek zadań SP (audio) wołają `osSendMesg`. Z wątku spoza gry `osSendMesg` nie dotyka kolejki gry: wkłada komunikat do `external_messages` (`moodycamel::BlockingConcurrentQueue`, `ultramodern/src/mesgqueue.cpp`).
- [V] Komunikat do kolejki gry dostarcza dopiero wątek gry, który akurat działa: w `osSendMesg`/`osJamMesg`/`osRecvMesg` (`dequeue_external_messages`: pętla `try_dequeue` plus nieblokujący `do_send`) lub wątek bezczynności (`yield_self_1ms` → `wait_for_external_message_timed`, 1 ms). Model wątków jest kooperacyjny: dopóki wątek gry nie wywoła funkcji systemu, **nikt** komunikatów nie dostarcza.
- [V] `do_send(..., block=false)` przy pełnej kolejce docelowej zwraca `false`. Wynik był ignorowany, więc **komunikat ginął po cichu**.
- [V] `try_dequeue` bez tokenu konsumenta wybiera podkolejkę producenta o największym `size_approx` spośród pierwszych trzech niepustych (`thirdparty/concurrentqueue/concurrentqueue.h`, ok. linii 1125–1156). **Kolejność wyjmowania między wątkami nie jest chronologiczna**: zaległe komunikaty VI (jeden producent, długa podkolejka) wychodzą przed komunikatami zakończenia zadań (inni producenci, krótkie podkolejki), choć powstały później.

### 8.3 Przebieg zdarzeń [V]

1. Wątek gry przez dłuższy czas nie wywołuje żadnej funkcji systemu (długa praca procesora, zapis pliku, obciążenie systemu).
2. W tym czasie wątek VI wstawia 60 komunikatów 0x29A na sekundę (co 16,7 ms), a wątek zadań SP lub grafiki wstawia komunikat zakończenia zadania, które wystartowało tuż przed przerwą (0x29B/0x29C).
3. Po przerwie wątek gry woła `dequeue_external_messages`. Zalegają setki zdarzeń: najpierw wychodzą komunikaty VI, komunikat zakończenia dopiero na końcu paczki.
4. `interruptQ` ma 8 miejsc i nikt jej w trakcie paczki nie opróżnia (odbiorca `__scMain` ma wyższy priorytet, ale nie działa, dopóki trwa dostarczanie). Pierwsze 8 komunikatów wchodzi, reszta (w tym 0x29B) trafia w pełną kolejkę i **ginie**.
5. `curRSPTask` pozostaje ustawione na zadanie audio na zawsze. Zadania graficzne czekają w liście (stan 3), scheduler gry nie dostaje komunikatu typu 2, GameThread nie dostaje tokenu klatki: ekran ładowania bez końca, a wątki VI, bezczynności, grafiki i zadań SP nadal działają (retrace nadal jest obsługiwany, tylko nie ma klatek).

Przykład (test wymuszony, bez poprawki; czasy w ms od startu procesu, `E` = komunikat wstawiony przez wątek zewnętrzny, `X` = komunikat odrzucony przy dostarczaniu, numer = pozycja w paczce):

```
6399.43  gra: osSpTaskStartGo(zadanie audio), potem sztuczna przerwa 400 ms
6399.51  wątek zadań SP: audio gotowe -> E 0x29B   (pierwszy komunikat w kolejce zewnętrznej)
6415.95 ... 6799.31  wątek VI: 24 x E 0x29A co 16,7 ms
6799.50  gra wraca; dequeue_external_messages: paczka 25 komunikatów
         pozycje 1..8  : 0x29A (VI) -> wchodzą do interruptQ (kolejka pełna)
         pozycje 9..23 : 0x29A -> X (odrzucone)
         pozycja 24    : 0x29B -> X   <-- zakończenie zadania audio ZGUBIONE
         pozycja 25    : 0x29A -> X
dalej    : __scMain dostaje już tylko 0x29A, klatek brak (fr zatrzymane)
```

### 8.4 Dowody

1. [V] **Stan pamięci zamrożonego procesu (zawieszenie samoczynne, test `n_b`: pak użytkownika, kody użytkownika, autoload, pierwszy NEXT CHALLENGE po 58,4 s).** Proces pozostawiono żywy i odczytano pamięć:
   - `interruptQ` 0x800CBBD0: `validCount` = 0 (pusta); w buforze 8 slotów z wartością 0x29A (resztki po odebranych komunikatach); `__scMain` zablokowany na tej kolejce;
   - **`curRSPTask` = 0x8022D168: zadanie typu 2 (audio), stan 2, `msgQ` 0x800FB540**; `curRDPTask` = 0;
   - lista zadań graficznych: 0x800D64F0 → 0x800D6420 → … → 0x800D6558, typ 1, stan 3, `msgQ` 0x800CBB68;
   - kolejka schedulera gry 0x800CBB68 pusta (wątek 0x800CB4B8 zablokowany), kolejka klatek 0x800C31D8 pusta (GameThread 0x800C3010 zablokowany), wątek audio 0x800FB358 zablokowany na 0x800FB540;
   - `strace`: wątki VI, bezczynności, `__scMain` i scheduler gry nadal pracują co ok. 16 ms (retrace obsługiwany), brak tylko tokenów klatek;
   - zrzut wątków (`gdb`) ma tę samą sygnaturę co `hang_log.txt` użytkownika z Windows.
2. [V] **Eksperyment wymuszony** (`g1`, `g2`; test: po `osSpTaskStartGo` zadania audio nr 300 wątek gry śpi 400 ms; ekran tytułowy, bot tylko czeka). Zapis zdarzeń kolejki: patrz przykład w §8.3 (utrata 0x29B na pozycji 24 z 25). Zawieszenie po 13,1 s, `fr` = 151 i stoi. Stan pamięci `g2` ma **tę samą sygnaturę** co `n_b` (`curRSPTask` = 0x8022D938: zadanie typu 2; kolejka przerwań pusta z samymi 0x29A w buforze; GameThread, scheduler i audio zablokowane).
3. [V] **Kontrola** (`g0`, przerwa 30 ms, to samo miejsce): brak zawieszenia (`fr` = 1304 po 38 s).
4. [V] **Próg długości przerwy** (jednorazowa przerwa po starcie zadania audio nr 300, ekran tytułowy, bez poprawki):

   | przerwa wątku gry | wynik |
   | --- | --- |
   | 60 ms | bez zawieszenia |
   | 100 ms | bez zawieszenia |
   | 130 ms | bez zawieszenia |
   | 160 ms | **zawieszenie** (1 komunikat zakończenia odrzucony) |
   | 200 ms | **zawieszenie** |
   | 300 ms | **zawieszenie** |
   | 400 ms | **zawieszenie** |

   Próg zgadza się z rachunkiem: 8 miejsc kolejki przerwań, komunikat VI co 16,7 ms, plus jeden komunikat zakończenia: dziewiąty komunikat w paczce już się nie mieści (ok. 130–140 ms). Dokładny próg zależy od tego, ile komunikatów już leżało w kolejce [I].
5. [V] **Samoczynne zawieszenie bez wymuszania** (test `d_b`, bez poprawki, pak „formatted_empty”, w tym teście sztuczne 300 ms przed zapisem w `w64_race_exit`, cztery procesy testowe równolegle na dwóch rdzeniach, czyli duże obciążenie procesora): po ok. 19 minutach i 20 cyklach NEXT CHALLENGE gra stanęła na ekranie ładowania (`menu` = 32, `fr` stoi). Zapis zdarzeń: wątek zadań SP skończył zadanie audio i wstawił 0x29B, potem **przerwa w wątku gry 1334 ms** (naturalna, na ekranie ładowania), w tym czasie 80 komunikatów VI; w paczce po przerwie `X` 0x29B na pozycji 80 z 80. Źródło tej przerwy nie jest ustalone [?] (praca procesora przy ładowaniu i obciążenie testowe są kandydatami).
6. [V] **Naturalne przerwy w teście bez obciążenia**: przy każdym rozruchu ok. 72 komunikaty VI odrzucone (przerwa ok. 1,3 s przy starcie, w paczce są tylko komunikaty VI, więc nieszkodliwe), oraz średnio jedna duża przerwa (≥ 1,2 s) na przejście wyścig/ładowanie. Dopóki w czasie przerwy nie ma zadania RSP/RDP w toku, giną tylko komunikaty VI.

### 8.5 Dlaczego zawieszenie zdarza się „czasami” i dlaczego po NEXT CHALLENGE [I]

- [V] Warunki konieczne: (a) przerwa wątku gry dłuższa niż ok. 140 ms **i** (b) w chwili przerwy zadanie RSP/RDP jest w toku albo kończy się w trakcie przerwy. Warunek (b) jest rzadki w teście z pustym rendererem (zadania kończą się w ok. 0,1 ms), stąd w testach ok. 2 samoczynne zawieszenia w około stu przejściach wyścig/ładowanie (liczba orientacyjna: różne konfiguracje i obciążenie) [V], a nie przy każdym przejściu.
- [I] Z prawdziwym rendererem (RT64) zadanie graficzne może trwać dłużej niż 0,1 ms, więc okno (b) jest szersze i zawieszenie powinno wypadać częściej [N: nie mierzono].
- [I] Przejście po wygraniu wyzwania i kliknięciu NEXT CHALLENGE łączy trzy rzeczy: synchroniczny autozapis w wątku gry (`w64_race_exit`), przeładowanie frontendu (długa praca procesora w wątku gry; w teście ok. 1,3 s) i zadania audio/graficzne rozpoczęte tuż przed. Zgadza się to z obserwacją użytkownika (zawieszenie po „go to next challenge”). Który z tych składników jest u użytkownika źródłem przerwy, nie jest ustalone [?]; mechanizm utraty komunikatu jest ten sam.
- [?] Czy ten sam mechanizm bywa przyczyną zawieszeń przy innych przejściach (start wyścigu, wczytanie toru): ogólnie tak, jeśli występuje przerwa > ok. 140 ms z zadaniem w toku; nie obserwowano u użytkownika.

### 8.6 Czego nie ustalono

- [N] Zrzut pamięci zawieszenia na komputerze użytkownika (nie mamy); zgodność z `hang_log.txt` to zgodność sygnatury wątków, nie dowód [I].
- [?] Źródło przerwy wątku gry na komputerze użytkownika (czas zapisu, ładowanie, antywirus/synchronizacja folderu, obciążenie).
- [N] Wpływ prawdziwego renderera na częstość zawieszeń.
- [N] Czy utrata samego komunikatu 0x29C (RDP) blokuje scheduler tak samo: wynika z kodu (`__scMain` zeruje `curRDPTask` tylko po 0x29C, 0x8007D1F4), ale nie wywołano jej osobno. Dziennik diagnostyczny łatki (§10 A) w teście okresowym pokazał przypadki, w których oryginalny kod zgubiłby także 0x29C, więc takie sytuacje się zdarzają [V].

## 9. Test poprawki (kopia chmurowa)

Poprawka (§10, A): komunikaty zakończenia zadań (nie-VI) nie są gubione, tylko czekają na wolne miejsce w kolejce docelowej; kolejność jest przywracana po numerze nadanym przy wstawieniu do kolejki zewnętrznej; odrzucane mogą być tylko komunikaty „przerwań” VI i AI (jak przy pełnej kolejce na konsoli).

| test | wersja | warunki | wynik |
| --- | --- | --- | --- |
| `g0` | bez poprawki | jedna przerwa 30 ms (po starcie zadania audio nr 300), ekran tytułowy | bez zawieszenia |
| `g1`, `g2` | bez poprawki | jedna przerwa 400 ms | **zawieszenie** (utrata 0x29B), stan pamięci jak w `n_b` |
| `h1`, `i1`, `i2`, `j3` | **z poprawką** | jak `g1` | **bez zawieszenia**. Zapis zdarzeń `i2` i `j3`: 0x29B dostarczony jako **pierwszy** w paczce (pozycja 1), 17 komunikatów VI odrzuconych (nieszkodliwe), token klatki dochodzi po 0,4 ms. Dziennik diagnostyczny (`j3`): jedna linia „oryginalny kod by go zgubil (wcześniej w paczce 23 komunikatów, w kolejce 0 z 8 miejsc)” |
| `s_nofix` | bez poprawki | ekran tytułowy, losowe przerwy 150–400 ms co 300. start zadania, 100 s | **zawieszenie po 5,4 s** (`fr` = 35), utrata 0x29B |
| `s_fix`, `s_fix3` | **z poprawką** | jak `s_nofix` | **bez zawieszenia** (`fr` = 3402 i 3403 po 100 s), ok. 90 przerw, ok. 1000 odrzuconych komunikatów VI, **0 odrzuconych komunikatów zakończenia**. `s_fix3`: dziennik diagnostyczny osiągnął limit 20 wpisów (komunikaty 0x29B i 0x29C, które oryginalny kod by zgubił) |
| `x_nofix` | bez poprawki | pętla NEXT CHALLENGE + losowe przerwy co 400. start zadania | **zawieszenie w rozruchu po 6,6 s** (`fr` = 45), 2 odrzucone komunikaty zakończenia |
| `x_fix`, `x2_fix` | z poprawką (wersja bez dziennika) | j.w. | `x_fix`: bot naciskał A na 150 ms, a przerwa wątku gry (150–400 ms) potrafi całkowicie pokryć takie naciśnięcie, więc menu wyników nie dostało A (klatki szły, `fr` rosło, to **nie** jest zawieszenie schedulera, tylko artefakt bota); `x2_fix` z naciśnięciem 700 ms: 4 cykle NEXT CHALLENGE, potem bot stracił synchronizację w menu wyników (limit czasu kroku bota; klatki nadal szły, `fr` rosło), bez zawieszenia gry |
| `x3_fix` | **z poprawką** (wersja końcowa) | j.w., naciśnięcie 700 ms | **bez zawieszenia** w 1296 s: 10 cykli NEXT CHALLENGE, ok. 1150 przerw, `fr` = 56870, 0 odrzuconych komunikatów zakończenia (`dropSP` = 0), ok. 12 000 odrzuconych komunikatów VI (nieszkodliwe), dziennik `w64_msg_log.txt` osiągnął limit 20 wpisów. W 752 s bot zgłosił BLOKADA (utrata synchronizacji w menu wyników, jak w `x2_fix`), ale klatki szły do końca (`fr` rosło), więc to nie zawieszenie gry. Test przerwano ręcznie po ok. 1296 s |
| `y_fix` | z poprawką (wersja bez dziennika) | pętla NEXT CHALLENGE bez sztucznych przerw (przerwy tylko naturalne) | **bez zawieszenia**: skrypt przeszedł do końca ("koniec skryptu"): 40 cykli NEXT CHALLENGE w 2174 s, `fr` = 120772, 0 odrzuconych komunikatów zakończenia (`dropSP` = 0), ok. 3000 odrzuconych komunikatów VI, bez BLOKADA/ZAMROZENIE; `w64_msg_log.txt` nie powstał (wersja bez dziennika; bez sztucznych przerw) |

- [V] Wersje: „bez dziennika” = pierwsza wersja poprawki (numer kolejny, bufor, porządek), „końcowa” = ta sama plus dziennik diagnostyczny `w64_msg_log.txt`. Dziennik tylko obserwuje i nie zmienia dostarczania. Testy długie `x2_fix` i `y_fix` zaczęto przed dodaniem dziennika, `s_fix3`, `j3` i `x3_fix` uruchomiono na wersji końcowej.
- [V] Wersja testowa poprawki zawiera dodatkowo kod pomiarowy (zapis zdarzeń kolejki). Po usunięciu komentarzy i linii pomiarowych jej treść jest identyczna z proponowaną łatką (różnica: puste nawiasy klamrowe po usuniętych liniach pomiarowych). Czysta wersja (bez kodu pomiarowego) kompiluje się (clang, Linux, `-Wall -Wextra`: tylko trzy ostrzeżenia o nieużywanej zmiennej `mq` z istniejącego kodu `osSendMesg`/`osJamMesg`/`osRecvMesg`) [V].
- [V] Łatka nakłada się bez konfliktu poleceniem używanym przez `apply_patches` (`git apply --ignore-whitespace`) na czysty N64ModernRuntime `df7e820` z nałożoną dotychczasową `N64ModernRuntime.patch`, na pliki z końcami linii CRLF oraz na **aktualne pliki użytkownika** `mesgqueue.cpp` (6999 B) i `events.cpp` (23889 B) odczytane z jego dysku 29.12.2026 (sprawdzenie na kopii, nic nie zmieniono); sprawdzenie `--reverse --check` (idempotencja skryptu) też przechodzi. Oba pliki użytkownika są równe czystemu `df7e820` plus dotychczasowa łatka.
- [N] Nie sprawdzono: kompilacji w MSVC/MinGW na Windows, działania z prawdziwym rendererem, Steam Decka. Kod używa tylko standardowych elementów C++ (`std::vector`, `std::stable_sort`, `std::atomic`, `<cstdint>`, `<cstdio>`), więc [I] nie powinien sprawiać problemów, ale to trzeba sprawdzić budowaniem.
- [N] Wpływ na wydajność nie był mierzony osobno; w teście `s_fix` średnie tempo klatek wynikało głównie ze sztucznych przerw.

## 10. Propozycje (A WDROŻONA 29.12.2026 na zgodę użytkownika; B–F nie zastosowane)

**A. Łatka N64ModernRuntime (zalecana, przetestowana w chmurze).** Plik: `patches/N64ModernRuntime_komunikaty.patch` (wcześniejsza kopia propozycji w `docs/` została usunięta jako duplikat; zmienia `ultramodern/src/mesgqueue.cpp` i `ultramodern/src/events.cpp`).
- Co robi: (1) każdy komunikat z wątku spoza gry dostaje numer kolejny przy wstawieniu; (2) komunikaty wyjęte z kolejki współbieżnej trafiają do bufora, są sortowane po numerze i dostarczane w kolejności; (3) komunikat, który nie mieści się w pełnej kolejce docelowej, czeka na następną okazję (próba przy każdym `osSendMesg`/`osRecvMesg`, w pętli bezczynności co 1 ms) i nie wyprzedzają go późniejsze komunikaty do tej samej kolejki; (4) odrzucane są tylko komunikaty VI i AI (oznaczone jako „przerwania”), jak przy pełnej kolejce na konsoli; (5) bufor oczekujących ma limit 1024 (zabezpieczenie); (6) diagnostyka: gdy oryginalny kod zgubiłby komunikat zakończenia (komunikat nie mieściłby się w kolejce przy dostarczaniu w kolejności wyjmowania), łatka dopisuje linię do `w64_msg_log.txt` (obok `crash_log.txt` i `hang_log.txt`, w katalogu roboczym, tylko pierwsze 20 razy).
- Czego nie zmienia: komunikaty VI nadal giną przy zalewie (po długiej przerwie scheduler dostaje najwyżej 8 starych retrace, tak jak dotąd); kolejka `external_messages` i wątki bez zmian.
- **WDROŻONE 29.12.2026 (na zgodę użytkownika) [V]:** plik skopiowany do `patches/N64ModernRuntime_komunikaty.patch` (kopia robocza i `_export`), dodane linie w `apply_patches.bat` (obie kopie) i `apply_patches.sh`, wpis w `patches/README.md`, a łatka nałożona na `mesgqueue.cpp` i `events.cpp` w `port/Zelda64Recomp/lib/N64ModernRuntime` (wynik równy plikom z testu; `git apply --reverse --check --ignore-whitespace` przechodzi, więc `apply_patches` zgłosi „poprawki już nałożone"). Do wykonania przez użytkownika: `.\build.bat`. Skutek w grze [N], patrz weryfikacja niżej.
- Plan wdrożenia (wykonany, zostawiony dla odtworzenia): skopiować plik do `patches/N64ModernRuntime_komunikaty.patch`; w `apply_patches.bat` dodać `call :apply N64ModernRuntime N64ModernRuntime_komunikaty.patch || exit /b 1`, w `apply_patches.sh` dodać `apply N64ModernRuntime N64ModernRuntime_komunikaty.patch`; uruchomić `apply_patches.bat` (idempotentne, nakłada tylko brakującą łatkę); zbudować `.\build.bat`; dopisać pozycję do `patches/README.md`. Osobny plik łatki pozwala nałożyć poprawkę na już załatane źródła bez cofania poprzedniej.
- Weryfikacja u użytkownika po wdrożeniu: powtórzyć makro z kodami (1 okrążenie, autopilot, 150%) wiele razy; zawieszenie nie powinno wystąpić. Jeśli powstanie `w64_msg_log.txt`, jest to bezpośredni dowód, że u Ciebie zachodził ten sam mechanizm (komunikat zakończenia, który stary kod by zgubił) i że poprawka uratowała grę; brak pliku po wielu próbach oznacza, że przerwy z zadaniem w toku się nie zdarzyły.

**B. Mniej i krótsze przerwy w wątku gry (uzupełnienie, niezależne od A). Stan v1.2.2: zapis w tle i 118 → 2 zapisów WYKONANE (doc 89); zapis atomowy z kopią `.bak` i walidacja (C) odłożone do 1.2.3.**
- Zapis `wipeout64_pak.bin` atomowy: zapis do `wipeout64_pak.bin.tmp`, potem podmiana pliku (na Windows `MoveFileExW` z `MOVEFILE_REPLACE_EXISTING`, na Linuksie `rename`), plus kopia `wipeout64_pak.bak`. Usuwa utratę postępu przy przerwanym zapisie (§6).
- Zapis tylko przy zmianie danych i nie więcej niż raz na kilka sekund; 118 przepisań przy starcie sprowadzić do jednego (flaga „brudny” + zapis przy wyjściu z procesu).
- Zapis w osobnym wątku (kopia 32 KB do bufora, wątek zapisuje), z dołączeniem wątku przy zamykaniu gry. [N] Zmienia semantykę (zapis nie jest już zakończony przed następną klatką), więc wymaga osobnego przetestowania; po wdrożeniu A nie jest konieczny do usunięcia zawieszenia.

**C. Walidacja zapisu przed zastosowaniem (§5).** Sprawdzać zakres bajtu 2 (≤ 9) i inne pola używane jako indeksy; przy błędzie nie stosować danych, zapisać komunikat do logu i przemianować plik na `wipeout64_pak.bin.uszkodzony` zamiast cichego formatowania. Zapisać wynik autoload do logu (`w64_load_result`) i pokazać graczowi, gdy autozapis jest wyłączony.

**D. Diagnostyka. WYKONANE w v1.2.2 w części (doc 89): F12 i automatyczny zrzut także na Linuksie, `curRSPTask`/`curRDPTask`/`frameCount`/`validCount` w zrzucie, wyzwalacz „to samo zadanie RSP/RDP > 8 s”; nie wykonano: nazwy kolejek na których stoją wątki gry i liczników odrzuconych komunikatów.** Pierwotna propozycja: zrzut wątków (F12) także na Linuksie (wtedy pusty stub). W zrzucie: adres/nazwa kolejki, na której stoi każdy wątek gry, `validCount`, **`curRSPTask`/`curRDPTask`** (niezerowe przy bezczynnym wątku SP = zgubiony komunikat zakończenia), `frameCount`, licznik odrzuconych komunikatów zewnętrznych osobno dla VI i dla pozostałych. Dzięki temu ta klasa awarii jest rozpoznawalna od razu z `hang_log.txt`.

**E. Porządek (WYKONANE w v1.2.2, patrz doc 89; Linuksowy zrzut F12 zostawiony i rozszerzony).** Usunąć tymczasowy zapis wejścia (`W64_INPUT_REC` / `input_rec.enable`, `input_rec.txt`) i zrzut wątków F12 pod Linuksem z `main.cpp`, jeśli nie mają zostać; poprawić zamienione nazwy kursora w komentarzach (§2.5); poprawić doc 14 §14 (wykonane w dokumentacji, §11).

**F. Niezalecane.** „Pies stróżujący” wstrzykujący brakujący komunikat 0x29B/0x29C, gdy `curRSPTask` jest ustawione, a wątek SP bezczynny: leczy skutek, wymaga znajomości struktur schedulera gry i nie usuwa przyczyny (A ją usuwa).

## 11. Korekty wcześniejszych ustaleń

1. Doc 86 (dawna sekcja „Test headless w chmurze (28.12.2026)”): zatrzymanie w stanie `menu=28` było oknem Rumble Pak (czeka na A gracza), nie zawieszeniem; doc 86 przepisano jako streszczenie z tą korektą.
2. Doc 86: zdanie „odrzucone komunikaty (72) nie są przyczyną” było mylące. Odrzucane komunikaty VI przy rozruchu są nieszkodliwe, ale **odrzucenie komunikatu zakończenia zadania jest przyczyną zawieszenia** (§8). Podobnie hipoteza (1) z doc 86 „zgubiony komunikat zewnętrzny” okazała się prawdziwa.
3. Doc 14 §14: natywny rozruch wywołuje `func_8005A314(1,1,1,0)`, nie `(1,1,1,1)`; `func_8005AC14` rysuje tylko komunikaty „…DAMAGED”, nie jest walidatorem (poprawiono w doc 14).
4. Komentarze w `gen_toml.py` i `libultra_stubs.cpp` (nad `w64_race_exit`) miały zamienione nazwy kursora 1 i 2 w menu wyników (§2.5); poprawione w v1.2.2, kod bez zmian.
5. Moja wcześniejsza robocza hipoteza z 28–29.12 („zakleszczenie schedulera przy pacingu klatek”) była błędna: scheduler i wątki działają, brakuje jednego komunikatu zakończenia.

## 12. Narzędzia testowe i jak powtórzyć (tylko chmura, nie w repozytorium)

- Kopia robocza silnika z pustym rendererem i botem wciskającym przyciski (`W64_HEADLESS=1`), monitor wykrywający zamrożenie po liczniku klatek GameThreadu (`fr`), zapis zdarzeń kolejki komunikatów zewnętrznych (bufor pierścieniowy, zrzut przy zamrożeniu lub utracie komunikatu). Nic z tego nie trafiło do repozytorium ani do paczek; ROM i zapis użytkownika były w chmurze wyłącznie na potrzeby testów.
- Eksperyment wymuszony można powtórzyć w dowolnej kopii silnika: w `osSpTaskStartGo_recomp` (`librecomp/src/sp.cpp`) po `submit_rsp_task` dla zadania audio nr 300 uśpić wątek gry na 400 ms; bez poprawki gra staje, z poprawką działa dalej. Zrzut stanu zamrożonego procesu: odczyt pamięci procesu (`/proc/<pid>/mem`, baza rdram = mapowanie 512 MB rw) pól z §8.1.
- Zmienne środowiskowe testów (tylko wersja testowa w chmurze): `W64T_STALL_STARTGO_MS`/`_AT`/`_TYPE` (jednorazowa przerwa po starcie zadania), `W64T_STALL_PERIOD`/`_MIN`/`_MAX`/`_MASK` (przerwy okresowe), `W64T_TAP_HOLD_MS` (czas naciśnięcia przycisku przez bota), `W64T_SAVE_STALL_MS` (przerwa przed zapisem paka), `W64T_DUMP_AT_END` (zrzut zapisu zdarzeń na końcu skryptu).
- Dane dowodowe (tylko w chmurze, pliki tymczasowe): zapisy zdarzeń kolejki (`drop_log.txt`) z testów `g1` (bez poprawki) i `i2` (z poprawką), `d_b` (samoczynne zawieszenie), zrzuty wątków i pamięci `n_b`, tabela progów.
