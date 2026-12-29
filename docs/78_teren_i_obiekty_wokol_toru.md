# 78. Teren i scenografia wokół toru – skąd gra bierze rysowane obiekty

## [V] Jak działa (z asemblera)
- Sekcja toru (rekord 0x9C B) ma: `+0x1C` wskaźnik listy obiektów (s16 indeksy w `track+0x30`, maks. 200 obiektów), `+0x20` liczba, `+0x92` promień „blisko" (s16), `+0x94` promień dla sąsiednich sekcji (s16), `+0x96` flagi (bit 0 = promień ×2), `+0x98` indeks sekcji.
- Listy budowane **raz w RaceInit** w `func_8001A560` (pętla po sekcjach, wnętrze `func_8001A028` wklejone): obiekt trafia do listy sekcji, jeśli odległość do obiektu − promień obiektu (`obj+0x34`) − 0x400 < promień sekcji (sprawdzane też dla do 30 sąsiednich sekcji w przód/tył z `+0x94`).
- Tuż przed pętlą promienie ustawiane są wg liczby graczy (`0x8001A650`–`0x8001A6AC`): 2P `0x5FFF/0x5FFF`, 3P `0x4AA9/0x3000`, 4P `0x4AA9/0x2555`; **1P – promienie pochodzą z danych WAD** (nie zapisywane). Ten sam fragment ustawia `far` perspektywy `D_80089FC0` (1P 0x4000, 2P 0x5FFF, 3P 0x3000, 4P 0x2555).
- W wyścigu `func_80028AE4` (z `RaceRender`, raz na gracza) rysuje **tylko obiekty z listy aktualnej sekcji gracza** (`sekcja+0x1C/+0x20`), z wyjątkami zależnymi od toru (`0x800C5B2C`) i indeksu sekcji (`+0x98`): porównanie nazw obiektów (`memcmp 8000AD94` z tekstami przy `0x800012E0..0x800012F4`) pomija wybrane obiekty w wybranych zakresach sekcji.
- Wniosek [I]: teren/scenografia znika, bo nie ma go w liście aktualnej sekcji (promień danych WAD), niezależnie od liczby rysowanych sekcji toru (`draw_sections`), która dotyczy tylko `func_80016E34` (jezdnia/ściany sekcji).

## Zmiana (tylko 1P) [eksperyment]
- Hak w `gen_toml.py` (`func_8001A560`, przed `0x8001A6B0`): promienie `+0x92/+0x94` każdej sekcji ×`pc`/100 (max 0x7FFF), `pc` z `0x807FF1FC` ustawianego w `w64_state_log` = `draw_sections*150/22` (ds=35 → 238%; ds ≤ 22 → bez zmian). Wymaga `.\build_clean.bat --recomp`.
- Log `w64_diag.txt`: `r92`, `r94`, `f96` (flagi), `obiekty_sekcji` (liczba obiektów w liście sekcji gracza) – pozwala porównać z/bez zmiany.
- Ograniczenia [I]: obiektów w torze max 200; pula macierzy 204 (każdy obiekt = wpis) – dlatego tylko 1P; wykonane `cut` w diagnostyce nie obejmuje obiektów.

## Korekta pomiaru (2026-12-26 21:20) [V]
Diagnostyka czytała pola 16-bitowe z `rdram` bez korekty kolejności bajtów: rdram jest zapisany słowami 32-bitowymi w porządku host, więc **bajt = adres^3, półsłowo = adres^2** (jak `w64_p8` i `MEM_H`). Odczyty `r92/r94/+0x20` (i wcześniejsze `sec8e/sec98`) były przez to **błędne** – wniosek „listy obiektów puste, promienie ≈ 4" **jest nieważny**. Słowa 32-bitowe (wskaźniki, `sekcje`, `obiekty_toru`) były czytane poprawnie. Skan sekcji poprawiony (`^2`); wymaga ponownego pomiaru.

## Wynik poprawionego pomiaru + limity rysowania obiektów (2026-12-26 21:30)
**Pomiar [V]** (1P, ds=35, skala promieni 238%): wszystkie 310 sekcji mają `r92 = r94 = 32767` (0x7FFF, nasycenie po skalowaniu), listy obiektów sekcji: średnio 15,5, max 30, żadna pusta. Czyli **promienie przestały być ograniczeniem**, a teren i tak (wg użytkownika) nie rysuje się dalej.
**Limity w `func_80028AE4` [V, z kodu]** (obiekty z listy sekcji gracza, `+0x1C`/`+0x20`; tablica obiektów `*(0x80095D1C)`):
1. Głębokość widoku: `sp+0x2C = 0x80091C44[laps−1]` (bliska, 0x800 = 2048; ostatnie okrążenie 0xC00) i `sp+0x30 = 0x80091C64[laps−1]` (daleka, 0x9538 = 38200; ostatnie okr. 0x9088). Obiekt pomijany, gdy `z + r ≤ bliska` lub `z − r ≥ daleka`.
2. Test ekranowy: `x*160/z`, `y*160/z` względem promienia obiektu (+0x78) – poza ekranem pomijany.
3. Obiekty z nazwami dopasowanymi `memcmp` (`8000AD94`) wykluczane per tor (zakresy indeksu sekcji 0x6–0x4E, 0x59…, 0x6E…, 0xC8…, 0xF0…, 0x164+, 0x1A2+) [I: ukrywa elementy w określonych miejscach toru].
4. Sprzętowa płaszczyzna odcięcia perspektywy `D_80089FC0` (1P 0x4000) – wartość dalekiej granicy obiektów (38200) jest większa [I: jednostki widoku i `D_80089FC0` mogą być te same → odcięcie przy 16384 zanim zadziała limit 38200; nie zmierzone].
Do zmierzenia: liczba obiektów scenerii (`obiektow_scenerii`), sekcja gracza i długość jej listy (diagnostyka rozszerzona).

## Dalsze ustalenia (2026-12-26 21:40)
- **Pomiar [V]:** `obiektow_scenerii=0` oraz `sekcja_gracza`/`lista` – odczyty ze struktury statku/tablicy `0x80095D1C` nadal błędne (niepoprawny adres/układ) → **nie wiadomo [?]**, ile jest obiektów scenerii. Wiadomo tylko: listy sekcji mają max 30 wpisów przy nasyconych promieniach (limit listy w kodzie to 0x80 = 128, więc 30 nie jest limitem → scenerii z tej listy jest po prostu niewiele).
- **DrawTrackForPlayer `func_80017760` [V]:** dla toru `0x800C5B2C` = 1, 4, 5, 6 i wybranych zakresów indeksu sekcji gracza (`+0x98`) liczba rysowanych sekcji jest **na stałe** 0xC, 0xF lub 0x12 (12/15/18) zamiast `s0` (ds) – patrz 0x800179C0–0x80017AB8. Hak `w64_force_draw_dist` (zmienia tylko `s0`) tych miejsc nie obejmuje. Poza tym `a2 = s0−2` (0x80017AE0) – faktycznie rysowane ds−2.
- Dla trybu 2 graczy (`lbu 0x10(0x800C5B20)<3` itd.) inna gałąź, rysowanie sekcji pobocznych `func_80016764` w pętlach po `+0x66/+0x68` rekordu sekcji (listy sekcji „widocznych" `+0x30/+0x34`).
- **Wniosek:** ani promienie (nasycone), ani głębokość (38200) nie wyjaśniają braku terenu; teren prawdopodobnie jest geometrią sekcji (`func_80016E34`/`80016764`), a nie obiektami z listy – wymaga analizy `func_80016E34` (nie wykonana) [?].

## Analiza `func_80016E34` (2026-12-26 21:55) [V z kodu]
- Funkcja zbiera rekordy sekcji idąc po wskaźnikach następny/poprzedni (`+8`/`+4`, jeden z kierunków wg parametru `a3`) – do `a2` sekcji (parametr = ds−2), dodatkowo max 10 bocznych odgałęzień (`slti t2,0xA`, 0x800170F8) i maks. 0xA slotów; sekcje zapamiętuje na stosie (0x38..).
- Dla każdej zebranej sekcji rysuje **wszystkie grupy wielokątów sekcji** (`+0x90` = liczba grup, rekord 0x14 B: tekstura (`−4`), flagi (`−3`, bit 4 = inny wariant ładowania wierzchołków), kolory, 4 zakresy wierzchołków) przez `8000AA5C` – **bez odcinania per grupa/odległość**. Czyli geometria terenu będąca częścią sekcji rysuje się tak samo daleko jak droga (ds−2 sekcji).
- Sceneria niezwiązana z sekcjami (obiekty z listy sekcji gracza, `func_80028AE4`) ma limity z początku tego dokumentu (głębokość 38200, ekran, wykluczenia po nazwie, płaszczyzna odcięcia perspektywy 0x4000 [I]); lista obiektów sekcji ma ≤30 wpisów przy nasyconych promieniach.
- **Wniosek [I]:** „teren" zauważony przez użytkownika, który nie rysuje się dalej, to najpewniej obiekty scenerii (nie geometria sekcji) odcinane płaszczyzną perspektywy lub wykluczeniami; nie zbadane doświadczalnie [?]. Dalsze kroki (opcjonalnie): test skalowania `D_80089FC0` tylko dla obiektów scenerii; wyłączenie wykluczeń `8000AD94` na jednym torze.

## Eksperyment: płaszczyzna odcięcia (2026-12-26 21:35) – wynik negatywny [V]
`D_80089FC0` skalowane do 26065 (ds=35, 1P; potwierdzone w `w64_diag.txt`: `far=26065`) → **użytkownik: bez żadnej zmiany** w rysowaniu terenu. Płaszczyzna odcięcia nie jest ograniczeniem scenerii. Kod eksperymentu cofnięty (kopia `libultra_stubs.cpp.bak_far2_exp`). Pozostały niezbadane: wykluczenia po nazwie (`8000AD94`) [?], i możliwość, że „brakujący teren" to elementy, których gra na danym torze po prostu nie ma dalej (np. dane toru) [?].

## Stan końcowy (publikacja)
Eksperymenty (skalowanie promieni obiektów `+0x92/+0x94` hakiem w `func_8001A560`, skalowanie płaszczyzny odcięcia `D_80089FC0`) nie dały efektu i zostały usunięte z kodu. Zasięg rysowania toru ograniczony do 35 sekcji (launcher, config, silnik); artefakty graficzne powyżej tej wartości – przyczyna nieznana [?].

## Aktualizacja 2026-12-27 [I]
Prawdopodobna przyczyna artefaktów przy ds > 35 (i granicy 22 sekcji w oryginale) to przepełnienie `s16` współrzędnych wierzchołków toru – szczegóły i pomiar na danych ROM: doc 84 §13di. Eksperymenty z promieniami obiektów i `D_80089FC0` były więc w złym miejscu.

## Aktualizacja 2026-12-29 [V]
Daleka sceneria (promień list obiektów ×2, tylko 1P, doc 84 §13do–13ds) jest od teraz **regulowana w launcherze**: zakładka Obraz, „Zasięg terenu i obiektów wokół toru" 100–300% (domyślnie 200%), szczegóły i ograniczenia w doc 84 §13dt.
