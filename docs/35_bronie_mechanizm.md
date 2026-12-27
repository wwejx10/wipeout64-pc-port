# 35. Bronie a 60 FPS – mechanizm i skan skutków ubocznych (część 1)

Legenda: [V] = sprawdzone w kodzie portu (`libultra_stubs.cpp`) lub w asemblerze gry, [I] = wniosek, [?] = nieustalone. Cel: ustalić, czy **wszystkie bronie** działają poprawnie przy renderze 60 Hz / logice 30 Hz. Bez zmian w kodzie – tylko analiza. Status: **część 1 (mechanizm + skan wszystkich handlerów); analiza każdej broni osobno jest w toku** (lista na końcu).

## 1. Mechanizm [V]
- `RaceUpdate` (logika statków, spawn pocisków z przycisku, doc 13) wykonuje się co 2. klatkę (30 Hz). Logika **encji/pocisków** (`func_800368E0` w `RaceRender`, doc 26) wykonuje się w KAŻDEJ klatce renderu (60 Hz) – handlery broni (`encja+0x44`) zaczynają od testu `D_8008A9D0 != 0` (doc 25).
- **Klatka z aktualizacją:** port przed `RaceRender` podmienia pozycje i kąty statków na wartość środkową `(poprzednia+obecna)/2` (`w64_rr_begin_core`), po renderze przywraca tylko te pola (`w64_rr_end_core`). Skutek [V z kodu]: kolizje i trafienia pocisków na tej klatce liczą się względem pozycji statków **przesuniętych o pół kroku wstecz**, a nie względem pozycji końcowej jak w oryginale [I: może minimalnie przesuwać moment trafienia; test w grze nie wykonany].
- **Klatka pomijana (skip):** `RaceUpdate` nie jest wołany, ale encje i tak wykonują krok w `RaceRender` (potrzebne do rysowania). Po renderze port **cofa**: tablicę encji (`D_8009BEDC`, 0x34×0x48 B), tablicę slotów (`D_800A9EB8`, 64×8 B), całą tablicę statków (zachowując liczniki zabójstw `+0xF0`) oraz zakresy `w64_state_ranges` (0x80089000–0x80092180, 0x800921A0–0x80098000, 0x800CDE90–94, 0x800CE6B8–C4, 0x8009BC40–68, 0x800A9FF0–A008) i licznik animacji tekstur. Obrażenia i eliminacje są na tej klatce blokowane hakiem w `func_80042764` (flaga `0x807FF1F0`).
- Konsekwencja [I]: **stan logiczny** broni (położenie, życie, timery) liczy się raz na krok 30 Hz – klatka pomijana pokazuje encje o jeden krok „do przodu" i go odrzuca (encje rysowane co 2. klatkę identycznie, stąd ruch pocisków w 30 Hz, statki interpolowane w 60 Hz).

## 2. Skutki uboczne, które NIE są cofane na klatce pomijanej [V skan]
Skan (`/tmp/w/an.py`: domknięcie wywołań każdego handlera w zakresie 0x80036000–0x80044800; zapisy pod adresy bezwzględne spoza cofanych zakresów; wywołania `PlaySfx`/rumble/RNG/cząsteczki). Ograniczenie: zapisy przez wskaźnik (pula cząsteczek, sterta) skan widzi tylko jako wywołania funkcji cząsteczek.
| handler (typ) | PlaySfx | rumble | RNG | cząsteczki | zapisy poza cofanymi zakresami |
|---|---|---|---|---|---|
| `8003BC14` (0, 25–28) | – | – | – | – | – |
| `8003DB88` (2) | 1 | – | – | – | – |
| `8003D8D8`→`8003CF94` (5, Electro Bolt) | 3 | 2 | – | `800664EC` | `0x800A0F34` (licznik graficzny, niegrywalny), przez `func_80042764`: 0x800A1044, 0x800A5E18–20 (kamera śmierci, gate hakiem) |
| `8003EB8C` (7 AutoPilot) | – | – | – | – | – |
| `8003C7B8`, `8003CBA0` (9,10) | – | – | – | – | – |
| `8003AD60` (11) | – | – | – | – | – |
| `8003E2D4` (13) | 1 | – | – | – | – |
| `8003A2F4`→`8003A220` (15, Mini Gun) | – | – | – | – | **`0x800AAED4–D7`** (flagi gracza, patrz §3) |
| `8003AFC8` (15) | – | – | – | – | – |
| `8003DD00` (16) | – | – | – | – | – |
| `8003FDF8` (18) | – | – | 1 | – | – |
| `8003A3F8` (19) | – | – | 2 | – | – |
| `80038A74` (20) | 1 | – | 2 | – | `0x800AD78C` (zapisywane, **nigdzie nie czytane** [V skan]) |
| `8003C168` (25–28) | – | – | 1 | – | – |
| `80038AD8`, `8003B23C`, `80039A18` (duże pociski) | 3–6 | 2–6 | 1–4 | `800664EC`, `800683D8`, `80068604/64` | `0x800A0F34`, `0x800AD78C`, + kamera śmierci |
- `0x800A0F34` ma 49 zapisów i 106 odczytów w kodzie rysującym (m.in. `DrawShips`) – to licznik/wskaźnik graficzny, nie stan gry [I].
- Wniosek [I]: dla **dźwięku, wibracji i cząsteczek** na klatce pomijanej wywołania się wykonują, a ich skutku port nie cofa. Pocisk trafiający w klatce pomijanej wywoła efekt, po czym klatka aktualizacji wykona trafienie ponownie (encja cofnięta) – możliwy **podwójny dźwięk/wibracja/wybuch** przy trafieniu (to samo co otwarty punkt „podwójny SFX"); `PlaySfx` z kluczem `a1 ≠ 0` (doc 32) dubel tłumi tylko, gdy ten sam klucz nadal gra.

## 3. Broń typu 15 = **Mini Gun** (korekta: nie Thunder Bomb, patrz doc 36) – dwuetapowy handler [V]
- Etap 1 `func_8003A2F4`: dla statku gracza ustawia `życie = 0x96` (150), zapisuje **flagę gracza `=1` w `0x800AAED4 + indeks gracza`** (gracze: `D_800A5E2C`, `D_800A9F8C/90/94`; 0x8003A38C/A3AC/A3C8/A3E0), po czym `encja+0x44 = 0x8003A220`. Dla statków spoza tych czterech (AI) tylko życie 0x96 i etap 2.
- Etap 2 `func_8003A220` (każda klatka z `D_8008A9D0≠0`): `życie −= 1`; jeśli ≠0 → tworzy encję **typu 0x14 (20)** (efekt/obrażenia, `func_80036A40`); gdy życie = 0: `ship+0xC1 = −1` i zerowanie flagi `AEDx` właściciela (0x8003A29C…).
- Flagę `AEDx` czyta wyłącznie `func_80027228` (przycisk broni, doc 13) [V skan] – prawdopodobnie blokuje ponowny strzał/zmianę, gdy bomba trwa [I; sens odczytu nieprzeczytany].
  - **Weryfikacja [V] (odczyt 0x800273EC–0x80027468):** `func_80027228` dla każdego gracza sprawdza bajt `0x800AAED4+p` (`lbu −0x512C…−0x5129`) razem z porównaniem numeru statku z numerem statku gracza p. Flaga **= 0** → skok do 0x80027468, czyli normalnej ścieżki przycisku broni (ustawienie `ship+0xC0` z bitu 0x40 drążka, a potem warunki osłony/paraliżu i `func_800372B8` – wystrzał). Flaga **≠ 0** → ta ścieżka jest **pomijana** (skok do 0x800274F8). Wniosek: **gdy Mini Gun jest aktywny (flaga 1, ok. 150 kroków), ścieżka wystrzału przyciskiem jest pomijana (czy coś innego w tej funkcji, np. zmiana broni, nadal działa – nie sprawdzone [?]); pomijany jest też stick-down/Rear Lock** (hak 0x8002746C leży na pominiętej ścieżce). Sprawdzone dla graczy 2–4 (0x80027408–0x80027444); dla gracza 1 (0x800273EC) analogicznie [I].
- 60 FPS [V logika / I wnioski]: życie liczy się raz na krok 30 Hz (encja cofana na klatce pomijanej). Flaga `AEDx` leży poza cofaniem – na klatce pomijanej może zostać wyzerowana o jedną klatkę renderu (≈16 ms) wcześniej niż w oryginale [I, pomijalne]. Dziecięce encje typu 20 tworzone na klatce pomijanej są cofane razem z tablicą encji.

## 4. Lista do zrobienia (broń po broni) [?]
Rockets (1), Missiles (2), Mines (3), E-Pak (6), AutoPilot (7), Shield (8), Turbo (9), Quake (12), typ 13, Thunder Bomb (14: `8003E2D4`), Mini Gun (15), Energy Sphere (16: licznik `D_800AAED8` poza cofaniem!), Power Snare (17), Shield Raider (18), Stealth (19); Electro Bolt (5) – część 4/6 doc 13 pokrywa większość. Dla każdej: odczyt handlera i spawnu, liczniki, niecofane zapisy, werdykt OK/ryzyko/błąd.
