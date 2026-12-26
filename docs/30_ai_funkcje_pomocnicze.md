# 30 – Pomocnicze funkcje AI: szeregowanie statków i punkt docelowy toru

**[V]** = z pseudokodu `Dynam.c.c` (tylko początki i struktura); **[I]** = wniosek. Dotyczy funkcji wołanych z `ShipBehavior_C` (doc 29).

## `func_80023588(statki, indeks)` i `func_80023674` (59 i 61 instr.) [V/I]
- Używają tablicy kolejności `D_800AA02C` (wskaźnik; wpisy 4-bajtowe, **s16 na +0x2 = numer statku**) i licznika `D_8009BC70` (s16, liczba wpisów). Pętla szuka pozycji statku `a3` w tablicy (porównanie `wpis+2 == a3`), po czym krok po kolejnych wpisach sprawdza `ship+0xB0 & maska` (flagi np. zniszczony/poza grą) i kończy, gdy trafi na statek bez flagi, albo przy warunku `< 0xF` (limit kroków).
- Zwraca numer innego statku (lub −1, gdy brak) – wołana w `ShipBehavior_C` przed wyborem procedury sterowania (doc 29).
- [I]: `func_80023588` = „następny w kolejności" (statek sąsiedni w klasyfikacji – rywal), `func_80023674` = analogiczna funkcja dla kierunku odwrotnego; która z nich idzie przed, a która za – nie sprawdzałem.

## `func_80022F38(?, statki, wektor_wyj, indeks)` (38 instr.) [V]
- Pobiera sektor toru statku (`ship+0x8`) i jego indeks `ship+0xCC` (u16).
- Woła `func_8001812C(sektor, a2, 0, sp+0x10)` (rzut punktu na sektor) i wpisuje do `a2[0..2]` różnicę: `D_800A9F9C[ship+0xCC][+4/+8/+0xC] − rzut[0..2]` (trzy składowe, tablica `D_800A9F9C` ma wpisy po 16 B – punkty linii toru/„racing line") [V adresy; nazwa „racing line" – I].
- Wynik: wektor od statku do punktu docelowego na torze – wejście do sterowania.

## `func_80022FD0` (134 instr.) [V/I]
- Woła `func_800231E8` dwa razy (dla statku i dla rywala; wyniki `s16` w `sp+0x10..0x16`), ogranicza wartości (`min/max` z wartością przeciwną – clamp symetryczny), potem różnicuje je – obliczenie odchylenia pomiędzy statkiem a rywalem (wersja sterowania „z rywalem" – wywołana z `ShipBehavior_C` gdy `func_80023588` zwróci statek, doc 29).

## Kto buduje kolejność statków (`D_800AA02C`, `D_8009BC70`) [V]
- W `func_800661D4` (inicjalizacja, 0x80066438–0x80066468) są dwa wywołania alokatora `0x8000E990`: (1) rozmiar **0x3C = 60 B** (`a1 = 0x3C`, `a3 = 0x2C1`), wynik zapisany do **`D_800AA02C`** (zapis w delay slocie drugiego `jal`, 0x8006645C) – 60 B = 15 wpisów po 4 B, czyli jeden wpis na statek; (2) rozmiar **0x2580 = 9600 B** (`a3 = 0x2C2`), wynik do **`D_800A9F9C`** (0x80066468) – 9600 B / 16 B = **600 wpisów** tablicy punktów toru (maks. liczba sektorów) [V rozmiary; wniosek o liczbie wpisów z rozmiaru wpisu 16 B – I].
- `func_80012760` (inicjalizacja parametrów statków) zeruje `D_8009BC70` (0x80013B80) i wypełnia bufor: dla każdego statku zapis numeru statku na `wpis+2` i inkrementacja licznika (0x80013BD0–D4).
- **`func_8001FB60`** (233 instr., wołana z `func_8001F710`, a ta z `RaceUpdate`) **co wywołanie przebudowuje listę**: dla każdego statku bez flagi `ship+0xB0 & 0x8000` wpisuje klucz `u16 = D_800A9F9C[ship+0xCC][+0]` (pierwsze pole 16-bajtowego wpisu tablicy punktów toru indeksowanego sektorem statku) i numer statku, ustawia `D_8009BC70 = liczba wpisów` (0x8001FC44), a następnie sortuje listę (porównanie kluczy; przy równych kluczach rozstrzyga odległość – wektory różnic `+0x44/48/4C` względem sektora, 0x8001FCBC–FD44) [V struktura; kierunek sortowania – I].
- Wniosek: kolejność statków to **ranking po pozycji na torze liczony w każdym `RaceUpdate`**, czyli z częstotliwością 30 Hz. Na klatce pomijanej `RaceUpdate` nie jest wywoływane, więc ranking nie jest przeliczany [V z doc 11]; zmienne `D_800AA02C` (bufor w heap) i `D_8009BC70` (0x8009BC70 – w zakresie `0x8009BC40–68`? NIE: leży 8 bajtów powyżej `0x8009BC68`, więc **poza** przywracanym zakresem) – skutek nie sprawdzany.

## Ustawienie pozycji startowych w `func_80012760` (`LoadTrackObjects`) [V, `scenedraw.c` 0x800139F8–0x80013B64]
Dla każdego z 15 statków (indeks `s3`, pętla do 0xF):
- dwa wywołania `func_8001812C(sektor, punkt, 0 / 2, sp+0x28 / sp+0x38)` (rzut punktu na lewą/prawą krawędź sektora?), średnia (`(a+b)>>1`) daje punkt środka → `ship+0x44/0x48/0x4C` = środek + przesunięcie `s16` z danych startowych (`+0x8/+0xA/+0xC`, mnożone ×80 ≈ `(v<<2 + v)<<4`),
- `ship+0xCC` i `ship+0xCE` = `sektor+0x98` (u16, indeks odcinka toru),
- `ship+0xB4 = ship+0xB8 = (s16) D_800A9F9C[ ship+0xCC ][+0]` (klucz postępu na torze – tak powstaje wartość używana potem w rankingu, doc 11/24),
- `ship+0x74` = kąt z `func_80014C30(dx, dz)` (kierunek startowy względem sektora).
Tablica `D_800A9F9C` jest tu tylko czytana; wypełnia ją `func_80018B20` (niżej).

## Kto wypełnia `D_800A9F9C`: `func_80018B20` (wołana z `RaceInit`) [V, asembler 0x80018BF0–0x80018F98; pseudokod nie zdekodował tej funkcji]
- Przechodzi po liście sektorów toru (lista dwukierunkowa; wskaźnik głowy w `*(track+0x20)`, następny sektor w `sektor+0x8`, indeks odcinka w `sektor+0x98`). Dla każdego sektora zapisuje wpis 16 B pod indeksem `sektor+0x98`: `+0` = s16 klucz postępu (licznik `t2`, rośnie o 4 na sektor, 0x80018E90), `+4/+8/+0xC` = 0 (później wypełniane).
- Sektory z flagą `sektor+0x96 & 0x10` (odgałęzienie toru – dwie ścieżki o różnej długości): obie gałęzie dostają klucze rozłożone proporcjonalnie (dzielenie `4·dłuższa/krótsza`, 0x80018CE8–D58), tak by klucze obu ścieżek zgadzały się na końcu rozwidlenia.
- Równolegle powstaje lista numerów sektorów (s16 kończona wartością −1, 0x80018EAC) zapisywana przez wskaźnik `a3`.
- Po przejściu: `D_800A10C2 = t2` (0x80018EC4) – łączna „długość" toru w jednostkach klucza.
- Drugi przebieg (0x80018EC8–F98, liczba sektorów z `0x800A5E34`): dla każdego sektora wywołuje `func_8001812C(sektor, lista, 0, sp+0x5C8)` i zapisuje trzy słowa wyniku do `wpis+4/+8/+0xC` – **punkt na torze (x, y, z)** odpowiadający sektorowi; to z tego punktu `func_80022F38` liczy wektor celu AI (wyżej).
- Wniosek [I]: `D_800A10C2` = długość toru w jednostkach klucza; `ship+0xB4` (klucz) rośnie od 0 do `D_800A10C2` wzdłuż toru; `ship+0x98` (doc 21: `*(ship+0x8)+0x98`) to indeks sektora.

## Nieustalone
- Treść `func_800231E8`, `func_8001812C`, formuła skrętu/ciągu w `ShipBehavior_C` (po 0x80021D00).
