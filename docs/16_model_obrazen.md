# 16 – Model obrażeń i energii statków (analiza statyczna + dane z ROM-u)

Oznaczenia: **[V]** = odczytane z kodu/ROM-u (adresy sprawdzone), **[I]** = wniosek bez testu w grze. Adresy wirtualne N64. Dane z ROM-u (tablice, stałe) odczytane bezpośrednio z `baserom.z64`.
Powstało przy badaniu błędu licznika eliminacji w 60 FPS (patrz `11_hud_timery_60fps.md`).

## 1. Funkcje i zmienne
| co | adres | opis |
|---|---|---|
| `func_80042764(typ, idx_statku, encja)` | 0x80042764 | **nakładanie obrażeń** (i zaliczanie eliminacji); `typ` = typ obrażeń (1..130), `encja` = wskaźnik pocisku lub 0; wynik nieużywany przez wywołujących [V] |
| `D_8009BCE0[16]` | 0x8009BCE0 | **suma obrażeń** statku (rośnie przy trafieniu; ujemne obrażenia = leczenie, dolne ograniczenie 0) [V] |
| `func_80020CF8(idx)` | 0x80020CF8 | **maksymalna energia** statku: statek ginie, gdy `D_8009BCE0[idx] >= func_80020CF8(idx)` [V] |
| `func_8004264C(&out, typ)` | 0x8004264C | typ broni → wartość obrażeń z tabeli `0x80091EA0` [V] |
| `func_80042728(&dmg, typ)` | 0x80042728 | podwojenie obrażeń (`×2`) dla wybranych typów [V] |
| `D_800A9F08` | 0x800A9F08 | klasa prędkości (0..3) wybierana w menu – skaluje obrażenia typu 17 i naprawę w boksie [V] |
| `ship+0xF0` | struktura statku | **licznik eliminacji** (napis ELIMINATIONS w HUD, `func_80030E38`); zwiększany w `func_80042764` (0x80042EF8) przy zniszczeniu statku, o ile znany jest zabójca; zerowany w inicjalizacji (0x80012EF0) [V] |

## 2. Typy obrażeń (switch w `func_80042764`, tablica skoków 0x80001CC8, typy 1..130) [V]
| typ obrażeń | skutek |
|---|---|
| 1, 2, 3, 5, 12, 14, 15, 17, 18, 19, 23, 24, 25 | obrażenia broni = `func_8004264C(typ)` (tabela niżej) |
| 21 | **−50** (leczenie o 50) |
| 22 | **+10000** (natychmiastowa śmierć) |
| 128 | naprawa w boksie (pit lane): `D_80091EE0[D_800A9F08]` = **−10 / −20 / −30 / −40** zależnie od klasy prędkości; dla statków SI mnożnik z tabeli `0x80091EF0` (wszystkie 50 → ×0,5) [V]; wołane z `func_80043268` (RaceUpdate) przy statku w boksie |
| 129, 130 | **+10** (zderzenie): 129 – kolizje w `collide.c` (0x80026ACC), 130 – kontakt statek-statek w `Dynam.c` (0x80023DB4/DC8); przy 130 `D_800AAEC0 = idx` zapamiętuje „zabójcę" drugiej strony [V] |
| pozostałe (4, 6–11, 13, 16, 20, 26–35 …) | 0 obrażeń w tym switchu [V]; efekt takich encji jest inny (np. porażenie, patrz docs 13) |

### Tabela obrażeń broni (`D_80091EA0[16]` w ROM: 50, 100, 20, 20, 100, 40, 70, 50, 20, 150, 40, 20, 10, 20, 30, 40) [V]
Typ → klasa (indeks) → obrażenia (przed ewentualnym ×2):
| typ | klasa | obrażenia |
|---|---|---|
| 1 | 1 | 100 |
| 2 | 0 | 50 |
| 3 | 3 | 20 |
| 5 (Electro Bolt – docs 13) | 2 | 20 (+ porażenie 140 kroków) |
| 12 | 5 | 40 |
| 14 | 4 | 100 |
| 15 (broń ładowana) | 6 | 70 |
| 17 | 12..15 wg `D_800A9F08` | **10 / 20 / 30 / 40** (rośnie z klasą prędkości; wygląda na pociski ciągłe, np. Mini Gun [I]) |
| 18 | 7 | 50 |
| 19 | 8 | 20 |
| 23 | 9 | **150** (najsilniejsza) |
| 24 | 10 | 40 |
| 25 | 11 | 20 |
Nazw handlowych broni nie przypisuję (patrz docs 13 – ROM nie ma ich jako napisów); numer typu obrażeń nie musi pokrywać się z numerem typu encji z `func_80036A40` (tam Electro Bolt to inny numer niż typ obrażeń 5) [I].

### Podwójne obrażenia (`func_80042728`, tablica 0x80001C60) [V]
×2 dla typów **1, 2, 3, 5, 12, 14, 15, 17, 18, 19, 22, 23, 24, 25** (wszystkie typy broni z tabeli i typ 22). Wywoływane przy 0x80042C08, gdy bajt `0x80091C28` (kod „podwójne obrażenia", flaga `0x28`; patrz docs 15 §3) jest ustawiony lub gdy włączony jest odpowiedni tryb (`D_800AA024`) [I].
**Weryfikacja [V]:** podwojenie wykonuje `func_80042728` (wołana z 0x80042C08): tablica skoków `0x80001C60` (ROM 0x2860, 25 wpisów, indeks = typ − 1) kieruje typy **1, 2, 3, 5, 12, 14, 15, 17, 18, 19, 22, 23, 24, 25** na kod `0x80042750` (`*a0 <<= 1`), a pozostałe (4, 6–11, 13, 16, 20, 21) na zwykły powrót `0x8004275C`. Lista jest dokładnie zgodna z podaną wyżej. Warunek wywołania (bajt `0x80091C28` lub tryb `D_800AA024`) pozostaje wnioskiem [I].

## 3. Maksymalna energia (`func_80020CF8`) [V, modyfikatory I]
Klasa zespołu = indeks statku / 3 (jak w docs 13 część 8): 0 Auricom, 1 Feisar, 2 Qirex, 3 Piranha II, 4 AG Systems. Energia bazowa z tabeli `D_8008A9A0` (ROM):
| zespół | energia bazowa |
|---|---|
| Auricom (statki 0–2) | 550 |
| Feisar (3–5) | 660 |
| Qirex (6–8) | 750 |
| Piranha II (9–11) | **1000** |
| AG Systems (12–14) | **330** |
Modyfikatory [I]: (a) dla statków SI w pewnych trybach wynik × `D_8008A9B4[klasa]`/100 (w ROM wszystkie wpisy = 50 → **50%**) – warunek: ścieżka `[0x800923F9] != 0` lub liczba graczy / identyfikacja statku (nieustalona dokładnie); (b) w grze dla ≥2 graczy statki ludzkie mają **+25%** (`wynik + 0,25·wynik`, stała 0,25 przy 0x80001228). **Uwaga o Phantom Pain:** hak cheatu zmienia klasę zespołu tylko w `func_80012760` (parametry jazdy) oraz model i broń; `func_80020CF8` wylicza klasę sama z numeru statku (tablica skoków 0x800011E0), więc **statki SI w Phantom Pain zachowują własną maksymalną energię** (330–750), a nie 1000 Piranhy II [V z kodu, bez testu w grze]. Jeśli chcemy pełnego „bycia Piranhą II", trzeba dodać hak na `func_80020CF8` (klasa = 3 dla statków SI).

## 4. Przebieg trafienia i śmierci w `func_80042764` [V/I]
1. Wejście: pomija wszystko, jeśli `ship+0xFC != 0` (pole ustawiane przez HUD, prawdopodobnie wynik wyścigu) albo przy trybach specjalnych (`D_800AA088 == 1`, flagi gracza `D_800AA010..1C`).
2. Wartość obrażeń z switcha (sekcja 2), modyfikacja dla trudności/gracza (`D_80091EE0/EF0`, tryb 128), anulowanie obrażeń dla statków wyłączonych (`ship+0x10 & 0x4000`), odpadniętych (`ship+0xB0 & 0x100`) i w niektórych trybach (`g_gameType` 1 lub 6 z `D_800C5B35 == 2`).
3. Cheat „Heaven or Hell" (hak 0x80042C6C w `gen_toml.py`) podstawia ogromną wartość przy obrażeniach > 0 → każde trafienie niszczy statek.
4. `D_8009BCE0[idx] += obrażenia`; przy wyniku < 0 → 0.
5. Gdy `D_8009BCE0[idx] >= func_80020CF8(idx)` i `D_800A9EC0[idx] == -1` (tablica -1 ustawiana w inicjalizacji; dla indeksów ≥ 4 czytane są sąsiednie zmienne – szczegół nieustalony): energia ustawiana na maksimum, dla graczy kamera/dźwięk/wibracja, potem **zaliczenie eliminacji**: `ship[zabójca].+0xF0 += 1` – zabójca = `encja+0x41` (właściciel pocisku) albo, przy typie 130, `D_800AAEC0`; **bez znanego zabójcy (np. upadek z toru, typ bez encji) eliminacja nie jest zaliczana** [V].
6. Dalsze efekty (0x80042F58..): `D_800AD700/D750[idx] = 255` (błysk/wskaźnik trafienia), dźwięk i wibracja gracza.
Samo zniszczenie statku (wybuch) wykonuje później kod statków na podstawie energii (ścieżka `Dynam.c`) [I].

## 5. Konsekwencje dla portu 60 FPS
Patrz `11_hud_timery_60fps.md` (audyt): hak w `gen_toml.py` pomija `func_80042764` na klatkach pomijanych; flaga pod `0x807FF1F0`.

## 6. Czego nie wiem
- Dokładnego warunku modyfikatora ×50% energii SI. Z pseudokodu `func_80020CF8` (0x80020D94..F28) [V]: mnożnik z `D_8008A9B4[klasa]` jest stosowany do statku, który NIE jest statkiem gracza (porównanie z `g_ship_p1..p4`, zależnie od `g_numPlayers` 1/2/…) oraz zależy od bajtu `D_800C5B30` (wartości 3 i 4 przełączają listę statków uznawanych za „ludzkie": przy 3 sprawdzane p1–p3, przy 4 p1–p4); statki gracza dostają zamiast tego mnożnik `0.25` (`0x80001228`) w grach ≥2 graczy. Czyli [I]: **w grze jednoosobowej statki SI mają 50% energii (po 50 z tablicy), a w grze wieloosobowej statki niebędące graczami także** – nie zweryfikowane w grze. Tryby `g_gameType` opisuje doc 17.
- Kto odlicza `D_800A9EC0` (60/6) w dół; znaczenie jego wartości 1–5 w HUD (szczegóły: doc 11). Rola i mechanizm „śmierć tylko raz" zostały ustalone (patrz doc 11 i 18).
- Które typy obrażeń odpowiadają jakim nazwom broni w grze (wymaga testu w grze).

> **Uzupełnienie (docs 53–57):** niezależna weryfikacja z ROM potwierdza tę tabelę wartości (doc 53), podwojenie ×2 (doc 54), maks. energię statków 550/660/750/1000/330 z AI ×0,5 i +25% w 2–4P (doc 55), eliminację i ostrzeżenie 75% (doc 56). Korekta: typ obrażeń pocisku `+0x42 == 0x15` to **21** (−50), nie 22 (doc 39/53).
