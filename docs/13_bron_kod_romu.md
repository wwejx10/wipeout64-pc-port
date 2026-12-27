# 13 – Broń i strzał: analiza kodu z ROM-u (Wipeout 64 USA Rev 00)

Legenda: **V** = odczytane z kodu, **I** = wniosek. Adresy to VRAM gry. Nazwy pól statku (`ship` = struktura 0x108 bajtów z tablicy `g_shipArray`).

## 1. Łańcuch wywołań [V]
`RaceUpdate` → pętla zachowań statków (`func_8001F710`) → `ShipBehavior_A` (`func_8002033C`) → **`func_80027228`** (obsługa przycisku broni) → **`func_800372B8`** (wystrzał) → `func_80036A40` (utworzenie encji pocisku w tablicy encji `D_8009BEDC`, typ = numer broni). `func_800372B8` woła też `func_80020F30` (drugie miejsce wywołania, prawdopodobnie AI).

## 2. `func_80027228(ship, ?, indeks_statku, pad)` [V]
Pola statku: **+0xBE = aktualna broń** (0 = brak), +0xC0 = flaga trybu „alt" (z bitu 0x40 analogu `pad+0xC`), +0xB0 bit 0x100 = blokada, +0x10 bit 0x4000 = statek wyłączony/zniszczony.
- **Broń 16 (tryb ciągły, np. broń z ładowaniem/serią)**: licznik `D_800AAED8[gracz]` (s16, maks. 60). Rozpoczęcie: zbocze `pad+4 & 0x2000` przy liczniku 0; kontynuacja: **stan trzymania** `pad+2 & 0x2000`. W trakcie trzymania licznik rośnie co krok logiki, wołane `func_800686F4(gracz, ...)` (dźwięk/efekt ładowania) i `func_800700CC` (losowanie). Puszczenie: `func_8007006C` zatrzymuje dźwięk (obiekt `D_8009730C`) i gra `PlaySfx(32)`.
- **Pozostałe bronie (jednorazowe)**: wymagają **zbocza** `pad+4 & 0x2000` i `ship+0xBE != 0`. Dodatkowo sprawdzane flagi `D_800AAED4..7` (po jednej na gracza 1–4 – prawdopodobnie „gracz ma kontrolę/nie jest AI") albo tryb `g_gameType == 1`.
  - Gdy ship+0x10 ma 0x4000 lub ship+0xB0 ma 0x100 → dźwięk odmowy `PlaySfx(26, 255)` (brak wystrzału).
  - W przeciwnym razie: `func_800372B8(…, typ_broni)`; jeśli `D_80091C24 != 0` dodatkowo `func_80043A08(g_shipArray, indeks)` (hook trybu specjalnego/nagrywania, I).
- **Wniosek o 60 FPS [V]**: bez zatrzasku zbocza (patrz 12) pierwszy typ broni (ciągły) działał, bo używa stanu trzymania, a pozostałe losowo – zgodnie z obserwacją.

## 3. `func_800372B8(a0, a1, ship_idx, typ)` [V]
- Dla statków graczy (`g_ship_p1..p4`) i typu **2** ustawia `ship+0xC1 = ship+0xC2` (jeśli ≠ −1) gdy `ship+0xC0 != 0` – wybór wariantu/celu pocisku.
- Tworzy pocisk: `func_80036A40(…, typ)`.
- Wibracje: dla każdego gracza wywołuje `func_80049738(2, pad)` (Rumble Pak, krótki impuls); dla jednego z typów tworzy dodatkowo encje 10 i 11 (efekt towarzyszący, I).

## 4. Dane/tabele powiązane
`D_800AAED8[4]` liczniki broni ciągłej (s16); `D_800AAED4..7` flagi graczy; `D_8009730C` uchwyt dźwięku ładowania; `D_800A9F8C/90/94` = `g_ship_p2..p4`.

## 5. Do zbadania dalej
Lista typów broni i ich numerów (`func_80036A40` – tablica typów encji), pola +0xC1/+0xC2, funkcja `func_80020F30` (strzał AI), `func_80043A08`, obsługa zbierania broni (ustawianie `ship+0xBE`), mapowanie przycisków (`D_8008A9F4`) i `func_80027648`.

---
# Część 2 – tabela typów encji/broni (`func_80036A40`) [V = z kodu, I = wniosek]

> **Korekta (docs/36):** kolumna „Typ” w tej tabeli jest przesunięta o 1 względem `ship+0xBE` (wynikała z indeksu tablicy skoków, a nie z typu = indeks+1). Poprawna, zweryfikowana tabela typ → handler jest w docs/36; szczegóły każdej broni w docs/37–50. Poniżej zostawiono treść oryginalną jako zapis przebiegu analizy.

`func_80036A40(?, ship_ptr, ship_idx, typ)` wpisuje do wolnego slotu tablicy encji (`D_8009BEDC`, 0x34 × 0x48 B) **funkcję obsługi (+0x44)**, życie/stan (+0x0, s16) i właściciela (+0x41 = indeks statku), po czym `func_800368E0` (z `RaceRender`) wywołuje co klatkę funkcję każdej aktywnej encji. Typ = indeks w tablicy skoków `jtbl_80001B28` (30 wpisów; typy 21–24 nic nie robią, 25–28 mają wspólną obsługę). Typ przekazuje się z `ship+0xBE` (numer posiadanej broni), ale ta sama funkcja tworzy też encje pomocnicze (np. 10/11 przy wystrzale – [V] `func_800372B8`).

| Typ | Funkcja obsługi | Rozmiar | Uwagi z kodu |
|---|---|---|---|
| 0 | `func_8003BC14` | 668 | pocisk; wołane `func_80041B90`, `func_8004069C` (kolizja/ruch); dla statku gracza `PlaySfx(32,160)` |
| 1, 12, 17 | **KOREKTA [V]:** to NIE jest wspólna ścieżka – w tablicy skoków `0x80001B28` (ROM 0x2728) każdy z tych typów ma osobny przypadek (1 → `0x80036B04`, 12 → `0x80036BC8`, 17 → `0x80036E04`). Wspólne ścieżki mają tylko typy **26–29** (`0x80036AE8`) oraz **4, 22, 23, 24, 25** (`0x80037264` = brak spawnu, tak samo jak typ spoza zakresu 1–30) | – | opis dźwięku 32 i „pocisków tego samego rodzaju” – niesprawdzone [?] |
| 2 | `func_8003DB88` | 376 | wołane `func_8003A7C8`, `PlaySfx(29)` |
| 3 | brak obsługi (typ pusty) | – | – |
| 4 | `func_8003D8D8` | 688 | wołane `func_8003CF94` |
| 5 | wspólna ścieżka, `PlaySfx(22)` | – | – |
| 6 | `func_80020F30` | – | **KOREKTA [V, doc 36]:** `func_80020F30` nie ma bezpośrednich wywołań (`jal`) i nie jest wołana z `func_800372B8`; adres jest wpisywany jako callback statku (`ship+0x104 = 0x80020F30`, 0x80036F78) przez **AutoPilot (typ 7)**; „typ 6” w tej tabeli to przesunięcie o 1 (E-Pak, bez encji) |
| 7 | `func_8003EB8C` | 392 | wołane `func_8003ED14` |
| 9 | `func_8003C7B8` | 1000 | pocisk z kolizją (`func_80041B90`, `func_8004069C`) |
| 10 | `func_8003CBA0` | 1012 | j.w., bliźniaczy do typu 9 |
| 11 | `func_8003AD60` | 616 | pocisk śledzący statek: czyta pozycję strzelającego (+0x44/48/4C), woła `func_8004069C`, `func_8003833C`; gracz → `PlaySfx(36,255)` |
| 13 | `func_8003E2D4` | 416 | wołane `func_8003E564`, `PlaySfx(29)` |
| 14 | `func_8003A2F4` | 260 | wołane `func_8003A220` (tworzy kolejną encję) |
| 15 | `func_8003AFC8` | 628 | **broń ładowana**: czyta licznik `D_800AAED8[gracz]`; `encja+0x42 = (licznik ≥ 60)` (pełne naładowanie) i zeruje licznik; startuje z pozycji statku (+0x44..0x50) przez `func_8004069C` |
| 16 | `func_8003DD00` | 396 | wołane `func_80044DF8`, `func_8003DE8C`; [V, doc 36/44] to **Power Snare (typ 17)**: życie gracza 0xF0, wybór celu w sąsiednich sektorach, `PlaySfx(0x43,0xA0)` |
| 18 | `func_8003FDF8` | 120 | krótka, losuje (`func_80070048`), wołana `func_8003FE70` |
| 19 | `func_8003A3F8` | 976 | losowanie (`func_800700CC/A8`), `func_80039A18` – efekt z losowością |
| 20 | `func_80038A74` | 100 | [V, doc 36/49] to **typ 21** (pomocniczy): po odliczeniu życia (<2) zapisuje cel w `0x800AD78C` i tworzy encję **typu 30** (pocisk namierzający) |
| 25–28 | `func_8003C168` | 1616 | duża, wspólna (wołane `func_8001CFAC` ×5, `func_8003BEB0`, `func_8003BF30`, `func_80040984`) [V, doc 36/49] obsługuje typy **26–29**, nie 25–28; rola konkretnej broni [?] |

## Wspólne mechanizmy [V]
- Wszystkie pociski sprawdzają, czy właścicielem jest gracz (`g_ship_p1..p4`). Dla **statków AI** życie encji (+0, s16) jest zmniejszane tylko gdy `D_8008A9D0 != 0` – regulacja agresywności/długości życia pocisków AI [I; częściowo [V] w doc 44 (Power Snare, AI czeka pod `D_8008A9D0`) i doc 49 (typ 21)].
- Dźwięki: 32 (wystrzał gracza), 36, 29, 22, odmowa 26.
- Zderzenia: `func_8004069C` (ruch/kolizja z torem i statkami), `func_80041B90`.
- Wibracje Rumble: `func_80049738(2, pad)` przy wystrzale.

## Czego tu nie ma (uczciwie)
Nie przypisałem **nazw handlowych broni** (rakiety, miny, turbo itd.) – ROM nie zawiera ich jako napisów (to grafika), a bez pomiarów w grze mapowanie `ship+0xBE → nazwa` byłoby zgadywaniem. Brakuje też: wartości obrażeń, prędkości, czasu życia, zasięgu każdego typu – wymagają odczytu stałych `f32` w funkcjach 3A…3F (np. `func_8003C7B8`, `func_8003C168`), oraz kodu **zbierania broni** (ustawia `ship+0xBE`; szukać zapisu do +0xBE poza `func_80036A40`). Następne kroki: lista zapisów do `+0xBE`, tablica losowania broni po podniesieniu, parametry pocisków.

---
# Część 3 – numery i nazwy broni (źródło zewnętrzne + zgodność z kodem)

Źródła: lista kodów Action Replay (almarsguides.com, „Wipeout 64 – Have Weapon Codes") i StrategyWiki „Wipeout 64/Weapons". Kody ustawiają bajt posiadanej broni statku, czyli to samo pole, co **`ship+0xBE`** w kodzie z ROM-u.

| `ship+0xBE` | Broń | Co robi (wg opisów gry) | Obsługa w kodzie [V/I] |
|---|---|---|---|
| 1 | Rockets (rakiety) | seria 3 rakiet z przodu, lecą prosto po terenie, drenują tarczę | typ 1: handler `8003BC14`, życie 0x28, PlaySfx(0x20,0xA0) [V, doc 36] |
| 2 | Missiles (pociski samonaprowadzające) | jeden pocisk, namierza także statki za nami („Rear Lock") | typ 2: handler `800396B4`; `ship+0xC0/0xC1/0xC2` to tryb Rear Lock, cel przedni i tylny [V, doc 80] |
| 3 | Mines (miny) | zrzut z tyłu statku | typ 3: handler `8003DB88` (miny; życie 3 gracz / 0x2B AI) [V, doc 36] |
| 5 | Electro Bolt | wiązka z przodu, powoduje utratę sterowności i drenaż tarczy; trzeba czekać na namierzenie | typ 5: handler `8003D8D8` [V, doc 36] |
| 6 | E-Pak | podnosi energię tarczy | typ 6: brak encji w spawnie, dalszy przebieg nieustalony [?, doc 36] |
| 7 | AutoPilot | statek leci sam (napis „AUTOPILOT" w `func_8002D350`) | typ 7: brak encji; `ship+0x104 = 0x80020F30`, `ship+0xC6 = 0x78` [V, doc 36] |
| 8 | Shield | tymczasowa osłona | typ 8: handler `8003EB8C`, życie 0x96 [V, doc 36] |
| 9 | Turbo Boost | gwałtowne przyspieszenie | typ 9: brak encji; `ship+0x9C = ship+0x9E`, `ship+0xA0 = 13` [V, doc 36] |
| 12 (0x0C) | Quake Disruptor | fala trzęsienia ziemi wzdłuż toru | typ 12: handler `8003AD60` [V, doc 36] |
| 13 (0x0D) | nieopisana („unknown thing" w źródle) | – | typ 13: handler `800396B4` (jak Missiles) [V, doc 36] |
| 14 (0x0E) | Thunder Bomb | duże obrażenia wszystkim widocznym statkom, niszczy miny | typ 14: handler `8003E2D4`, życie 24 [V, doc 36] |
| 15 (0x0F) | Mini Gun (tylko Feisar) | seria pocisków | typ 15: handler `8003A2F4` (Mini Gun, nie Thunder Bomb) [V, doc 36] |
| 16 (0x10) | Energy Sphere (tylko Auricom) | broń **ładowana**: trzymanie przycisku do licznika 60 | [V] `func_80027228` traktuje broń 16 jako ciągłą (stan trzymania, licznik `D_800AAED8`); `func_8003AFC8` odczytuje naładowanie [V] |
| 17 (0x11) | Power Snare (tylko Qirex) | broń super drużyny | typ 17: handler `8003DD00` [V, doc 36] |
| 18 (0x12) | Shield Raider (tylko AG Systems) | j.w. | typ 18: handler `800396B4` (jak Missiles) [V, doc 36] |
| 19 (0x13) | Stealth (tylko Piranha II) | niewidzialność | typ 19: handler `8003FDF8`, życie 0x96 [V, doc 36] |

Numery 4, 10, 11 nie występują jako broń do posiadania – to prawdopodobnie encje pomocnicze (efekty/rozpad), tworzone m.in. przez `func_800372B8` (typy 10 i 11).

## Potwierdzenia z kodu [V]
- `D_80091C24` jest flagą kodu „nieskończone losowe bronie" (kod AR `80091C24 0001`); `func_80027228` po wystrzale woła przy niej `func_80043A08`, czyli ponowne losowanie broni.
- Broń 16 jest jedyną z obsługą „trzymania" – zgadza się z Energy Sphere (ładowana kula Auricom).
- Wybór stanu „rear lock" przez `ship+0xC0` (bit 0x40 `pad+0xC` = drążek analogowy pociągnięty w dół, Y < −30; pełna analiza: doc 80) [V].

## Zastrzeżenie (stan po weryfikacji)
Kolumna „Obsługa w kodzie” tej tabeli została sprawdzona z asemblerem `func_80036A40` i poprawiona zgodnie z docs/36 (wcześniej miała przesunięcie o 1). **Nazwy broni** (kolumna 2) pochodzą nadal ze źródeł zewnętrznych [Z] (lista kodów Action Replay, StrategyWiki); ich zgodność z numerem potwierdzają zachowania opisane w docs/37–50. Pierwotne zastrzeżenie: przypisanie *numer broni → funkcja obsługi → efekt* dla typów oznaczonych [I] opiera się wyłącznie na zbieżności numeru z listą kodów oraz rozmiarze/wywołaniach funkcji, nie na zmierzonym działaniu. Do potwierdzenia: test w grze (ustawić `ship+0xBE` i obserwować), odczyt stałych liczbowych w funkcjach obsługi, oraz kod losowania broni po podniesieniu bonusu.

---
# Część 4 – Electro Bolt (typ 5): analiza kodu [V = potwierdzone czytaniem kodu, I = wniosek]

Analiza statyczna (bez testu w grze). Adresy z `RecompiledFuncs`. Konwencje: statek = `g_shipbase + idx*0x108`; encja broni = 0x48 B (`func_80036A40` iteruje tablicę encji co 0x48, wolna gdy `s16 +0 == 0`).

## 1. Utworzenie (`func_80036A40`, a3 = 5) [V]
- Tablica skoków `0x80001B28` (indeks = typ-1; odczyt z ROM, rom = vram-0x400+0x1000). Typ 5 -> `0x80036ED4`. (Pozostałe: typ1 `80036B04`, 2 `80036C58`, 3 `80036D98`, 4 `80037264`(brak), 6 `80036FC4`, 7 `80036F5C` (AutoPilot), 8 `80037168` (Shield), 9 `80037204`, 10 `80036C28`, 11 `80036C40`, 12 `80036BC8`, 13 `80036D08`, 14 `80036EB8`, 15 `80036D60`, 16 `80036B68`, 17 `80036E04`, 18 `80036CB0`, 19 `80037144`, 20 `80036D78`, 21 `80036E88`, 22-25 brak, 26-29 `80036AE8`, 30 `80036E64`.)
- Case typu 5: encja+0x44 (wskaźnik handlera) = `0x8003D8D8`; +0 (życie) = 0x28; +0x41 = indeks właściciela; +0x42 = 5 (typ); **`ship+0xBE = 0`** (broń zużyta); dla graczy (`0x800A5E2C`, `0x800A9F8C/90/94`) odtwarza dźwięk/wibrację `func_80014D38(0x13, 0xFF, 0xF, 0xF, 0x100)` i dźwięk 0x20.

## 2. Etap 1: celowanie/oczekiwanie – `func_8003D8D8` (handler encji) [V]
- Życie encji ustawiane na **0x8C (140 kroków logiki = ok. 4.7 s przy 30 Hz)**; dla właściciela-człowieka życie nie spada w tym etapie (wiązka „czeka na namierzenie"), dla AI spada tylko gdy `D_8008A9D0 != 0`.
- Szuka wolnego slotu w tablicy 4 rekordów namierzania (`a1+0x120`, krok 8, pole +4 s16 == 0). Brak miejsca -> życie 0 (broń przepada).
- Kopiuje z właściciela: pozycja (+0x14/18/1C >>8 do +0xC/0x10/0x14), prędkość (+0x54/58/5C >>6 do +0x1C/0x20/0x24), pozycja (+0x44/48/4C do +0x2C/0x30/0x34), kąty (+0x74/+0x76 do +0x3C/+0x3E), cel z `ship+0xC1` (do encja+0x40, -1 = brak celu); woła `func_800199B0` (ustawia obiekt graficzny wiązki). Zeruje `ship+0xC1 = -1`. Handler następnego etapu: encja+0x44 = **`0x8003CF94`**.

## 3. Etap 2: lot i trafienie – `func_8003CF94` (644 instr.) [V/I]
- Gdy `D_8008A9D0 == 0` pomija ruch (np. pauza) i tylko odświeża obiekt graficzny.
- Jeśli encja+0x40 != -1: samonaprowadzanie na statek-cel: wektor do celu = (pozycja celu - encja+0x2C..0x34) >>3; `func_80014C30` (atan2) daje kąty yaw/pitch do celu, różnica od bieżących (+0x3C/+0x3E) zawijana do ±0x800, skręt o **1/4 różnicy na krok**; prędkość = sin/cos kąta (+0xC/+0x10 -> +0x1C/+0x20, tłumienie `v -= v>>2`).
- Brak celu: leci prosto z prędkością startową.
- Kolizja: pętla po statkach (s0=0..); pomija statki odpadnięte (`ship+0xB0 & 0x8000`) i własnego właściciela (chyba że tryb gry `D_800AA0..-0x5FDC == 3`), z warunkami zespołowymi (`D_800C5B30+0x10` = 2/3/4: tryby drużynowe/pojedynek). Trafienie, gdy odległość `func_8001CEC4(...) < 100`.
- **Efekt trafienia [V]:** jeśli `ship+0x10 & 0x4000` (osłona/Shield aktywna) -> tylko obrażenia `func_80042764(5, idx, encja)`; inaczej, o ile `ship+0xB0 & 0x100` == 0: `ship+0x10 |= 0x8000` (flaga „porażony/utrata sterowności"), **`ship+0xC4 = 0x8C` (140 kroków utraty sterowności)**, potem też `func_80042764(5, idx, encja)` (typ obrażeń 5 = Electro Bolt). Dla właściciela-gracza wibracja `func_80049720/38(0x8C, port)`. Po trafieniu życie encji = -2 i slot namierzania zwolniony (`+4 = 0`), efekt dźwiękowy `func_80014D38(0xB, 0xA0, 0xF, 0xF, 0x100)`.
- Wniosek [I]: czas porażenia (140) liczony w krokach logiki 30 Hz, więc w porcie 60 FPS (render 60 Hz, logika 30 Hz) trwa tyle samo co na konsoli; cheat „tempo gry" go skaluje razem z logiką.
  - **Weryfikacja [V]:** licznik `ship+0xC4` jest zmniejszany w kodzie zachowania statku: `func_80020F30` (0x80022D6C–0x80022D7C, doc 58) oraz `func_8002033C` (0x800203F0–0x80020404); zerowany w 0x80022DBC. Logika statków wykonuje się co 2. klatkę, czyli 30 Hz (doc 35, 11), więc 140 kroków ≈ 4,7 s niezależnie od 60 FPS renderu. Wpływ cheata „tempo gry” – nie sprawdzony [?].

## 4. Co jest niepewne
- Dokładna nazwa pola `ship+0xC4` (licznik porażenia) i miejsce jego odliczania oraz skutek flagi 0x8000 w sterowaniu (zapewne blokada wejścia w `ShipBehavior`) – do potwierdzenia przez szukanie odczytów `+0xC4`.
- Rola `D_8008A9D0` (u AI decyduje o upływie życia pocisku); wartość początkowa w ROM nie zweryfikowana.
- Brak testu w grze: nie wiadomo jeszcze, czy w porcie zachowanie odbiega od konsoli.

## 5. Skutek porażenia na statku (uzupełnienie) [V]
- Flaga `ship+0x10 & 0x8000` + licznik `ship+0xC4` obsługuje `func_80020F30` (funkcja sterująca statku, ta sama co w autopilocie/SI; wskaźnik `ship+0x104`) w bloku `0x80022D5C..0x80022DC8`: w każdym kroku logiki `+0xC4 -= 1`, pozycja statku dostaje losowe szarpnięcie (współrzędne `+0x48`/`+0x4C`, losowanie `func_8001CFAC`, wartości rzędu ±0x4000>>…), a gdy licznik spadnie do 0: `ship+0x10 &= ~0x8000`, `+0xC4 = 0` (koniec porażenia).
- `func_8002033C` (ogólna aktualizacja statku) ma osobne odliczanie `+0xC4` (>0: dekrementacja; 0: dalsza logika), pomijane gdy statek odpadł (`+0xB0 & 0x8000`).
- Cheat „SI zamrożona" (hak wejścia `func_80020F30`) omija ten blok dla statków AI (ich porażenie nie upływa, ale też się nie rusza); cheat „autopilot" ma hak w tej samej funkcji (0x80022EB4) – nie koliduje z blokiem porażenia (0x80022D5C).
- Zachowanie Electro Bolta zależy od logiki 30 Hz (nie od klatek renderu), więc 60 FPS go nie zmienia.

## Część 6 – Electro Bolt: skutek na statku GRACZA (korekta Części 5)

Wniosek użytkownika: efekty wizualne są, ale sterowania nie czuć. Analiza `func_8002033C` (ShipBehavior_Player) potwierdza, że to **projekt oryginalnej gry, nie błąd portu**:

- Odliczanie `+0xC4` dla gracza: `0x800203F0..0x80020420` (>0: dekrementacja co tick logiki; 0: czyści flagę `+0x10 & 0x8000`). Czas porażenia = 0x8C = 140 ticków (~4,7 s przy 30 Hz).
- Gdy flaga `0x8000` ustawiona (`0x8002057C`): wibracja Rumble Pak (`func_80049720(2,0)` – tylko gdy `+0x10 & 4`) oraz **losowe szarpnięcie skrętu**: `+0x7A += rand%600 − 300` (`0x8002065C..0x800206A4`, `func_8001CFAC` = RNG). Wartość jest dodawana PO ograniczeniu skrętu, a w następnym ticku `+0x7A` jest znów wygładzane w stronę wychylenia gałki → efekt jest silnie tłumiony i średnio zerowy.
- Spowolnienie (`0x80020918`): z szansą 1/80 na tick (`rand % 80 == 0`) `+0x9C -= +0x9C>>2` (−25% prędkości napędu). Średnio ~1,7 takich zdarzeń w czasie porażenia.
- Efekty wizualne (iskry): pętla po 15 statkach w `0x8004460C` (`func_80069D00(ship+0x44,…)`) – to je użytkownik widzi.
- Hooki portu (`gen_toml.py`) NIE dotykają ścieżki gracza (`func_8002033C`); hooki `func_80020F30` dotyczą tylko SI/autopilota. Nic w porcie nie wyłącza tego efektu.
- Dla SI (`func_80020F30`, blok `0x80022D5C..0x80022DC8`) jest osobny, wyraźniejszy efekt: jitter pozycji `+0x48/+0x4C` – dlatego na przeciwnikach widać go lepiej.

Wniosek: trafienie działa (flaga, licznik, iskry, rumble), ale zamierzony wpływ na sterowanie gracza jest w oryginale bardzo słaby. Ewentualne wzmocnienie = hook w `0x80020584` (np. większa amplituda `+0x7A` i częstsze −25% `+0x9C`) – NIE wdrożone.

## Część 7 – Stealth (broń 19) u statków innych niż Piranha

- Stealth ustawia `ship+0xB0 |= 0x100` (też blokuje trafienia, patrz `func_80042764`). `DrawShips` (`func_800110A0`) przy tej fladze rysuje zamiast normalnej listy wyświetlania „ducha” (przezroczysta kopia modelu, `+0x2C` modelu statku).
- Duchy buduje `func_800146CC(idx_statku)` (wynik w `0x8008AAC0`, właściciel w `0x8008AAC4`; alokacja `func_8000E990` + kopiowanie list `func_80014618/80014644`, wstawia `SETOTHERMODE 0xB900031D`) oraz `func_80014884` (tablice per gracz `0x800AADC0/0x800AADD0` w trybie 3). Wołane z RaceInit (`func_80029A70`) TYLKO gdy statek gracza ma idx 9–11 (Piranha) lub tryb 3. Przy innych statkach lista = 0 -> `func_8004FA30` czyta adres 0 -> awaria (crash_log: `func_8004FA30` <- `func_800110A0`).
- Port: (1) hak `func_8004FA30` – `a1 == 0` = nie rysuj (zabezpieczenie); (2) hak `0x80011C3C` w `DrawShips`: poza trybem 3 buduje „ducha” dla modelu danego statku przy pierwszym użyciu (`func_800146CC`, z zachowaniem `0x8008AAC0/C`), cache per model (`ship+2 & 15`) w silniku (`w64_cheat(0x7FFFFFFF)` czyść, bit 30 zapis, bit 29 odczyt), czyszczony w RaceInit. Dzięki temu każdy statek (także SI) ma Stealth z własnym modelem.
- Niezweryfikowane w grze; do sprawdzenia: wygląd ducha, brak wycieków pamięci (alokacja raz na model na wyścig).

## Część 8 – Statki, modele i zespoły (podstawa dla Phantom Pain)

- **15 statków**, indeks 0..14; zespół = `idx / 3`. Kolejność ustalona z broni drużynowych (`func_80040984`: Energy Sphere / Mini Gun / Power Snare / Stealth / Shield Raider) i tabeli nazw w ROM (0x406C: AURICOM, FEISAR, QIREX, …): **0 = Auricom (0..2), 1 = Feisar (3..5), 2 = Qirex (6..8), 3 = Piranha II (9..11), 4 = AG Systems (12..14)**. Bronie wg wiki: Feisar Mini Gun, Auricom Energy Sphere, Qirex Power Snare, AG Shield Raider, Piranha Stealth.
- **Modele**: `func_80012374` ustawia `ship+0 = T[i]`, `ship+2 = T[i]+15`, `ship+4 = T[i]+30` (LOD0/1/2 w tablicy modeli), `T` (0x8008AE78, s16; w ROM statyczna na 0x8BA78, nadpisywana tylko gdy bajt 0x8008A990 != 0 – domyślnie 0) = **{3,8,13, 2,7,12, 0,5,10, 1,6,11, 4,9,14}**. Sloty: Auricom 3/8/13, Feisar 2/7/12, Qirex 0/5/10, Piranha 1/6/11, AG Systems 4/9/14. (Pierwsza wersja hooka brała tablicę z kodu `func_80012374`, która obowiązuje tylko przy fladze 0x8008A990 ≠ 0 – to był błąd; test w grze pokazał statki Feisar zamiast AG.) Wszystkie 45 modeli jest zawsze załadowane.
- **Phantom Pain** (`w64_cheat(19)`): hak w `DrawShips` (0x80011294) nadpisuje `ship+0/+2/+4` statków niebędących graczami na sloty `T[9 + idx % 3]` czytane z pamięci gry (Piranha II; dla innego zespołu zmienić 9 na 3*team). Tylko wygląd; statystyki bez zmian. Celem jest Piranha II (pomyłka w rozmowie: AG Systems to był objaw błędnej tablicy).
- **Statystyki statków** [V z kodu]: `func_80012760` (inicjalizacja 15 statków) wylicza klasę zespołu `a2` (r6) z indeksu statku `s3` (0..2→0, 3..5→1, 6..8→2, 9..11→3, 12..14→4) w `0x800131BC..0x80013208`, po czym (zależnie od klasy gry `[t8+8]`) czyta tabele parametrów jazdy `0x8008AB48…` (indeks `a2*2`; `ship+0x82/0x9E/0xAA/0xA8` w `0x80013250..0x800133D0`, `ship+0xA4/0xA6/…` w `0x80013418..`). Drugi, podobny blok (`0x80013CE0`) dotyczy trybu `[0x800923F9]` dla gracza.
- **Phantom Pain – statystyki**: drugi hak w `func_80012760` @`0x8001320C` ustawia `a2 = 3` (Piranha II) dla statków niebędących graczami, więc statki SI dostają parametry jazdy Piranhy; razem z hakiem wyglądu w DrawShips to „prawdziwy” Piranha. Broń drużynowa (`func_80040984`, wg `idx/3`) zostaje bez zmian (SI nadal ma swoją broń drużynową). Niezweryfikowane w grze.
- **Phantom Pain – broń**: hak na wejściu `func_80040984` ustawia `a0 = 9` dla statków SI, więc broń drużynowa SI = Stealth (0x13). Opis w launcherze zaktualizowany (wygląd + parametry + broń).
- **Co zostaje z oryginalnego zespołu przy Phantom Pain** [analiza statyczna, bez testu w grze]: zespół wyliczany z numeru statku (`idx/3` lub zakresy 0..2/3..5/…) występuje tylko w `func_80012760` (klasa parametrów jazdy), `func_80040984` (broń drużynowa) oraz pośrednio przez tablicę modeli `func_80012374` – wszystkie trzy podmienione. Pozostałe trafienia dzielenia przez 3 to menu/UI (`func_8006BA04`, `func_8005CC94/D104/EE8C`) i przeliczenia indeksów tekstur/palet (`func_8004FE0C`, `func_800510BC`, `func_80048188`, `func_8001C130`) – nie związane z zespołem. Tablica `0x8008AE48` (`-0x51B8`) jest indeksowana numerem toru, nie zespołem. Zostaje więc numer statku (pozycja startowa, kolejność na liście) i wszystko, co od niego zależy (pilot, ikony HUD/wyników – nieprzebadane).
