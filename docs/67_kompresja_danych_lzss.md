# 67. Kompresja danych w ROM – dekoder LZSS (`func_80010EF0`)

Legenda: [V] odczyt asemblera `0x80010EF0–0x80011090`, [I] wniosek, [?] nieustalone.

## Rola [V]/[I]
`func_80010EF0(const u8 *src a0, u8 *dst a1)` to **dekompresor LZSS** – jedyny w grze algorytm dekompresji użyty przez `TimDecompress` (`800104DC`, „Tim decompress”, tekstury/dane Tim) i `StreamRead` (`80010714`, strumień danych z WAD) [V: wołające z doc 61/04]. Zakończenie: znacznik końca (pozycja = 0) [V]. Segment danych z tablicami (np. glify fontu, doc 66) jest więc zapisany w ROM skompresowany i odtwarzany w RAM.

## Format strumienia [V]
- Bufor okna: **8192 bajtów na stosie** (`addiu sp, −0x2000`), indeks zapisu `t3` zaczyna od **1**, zawija się maską `0x1FFF` (okno 8 KB, pozycje 13-bitowe) [V]. Zawartość okna na starcie nie jest zerowana (stos) – zakładamy, że poprawne dane nigdy nie odwołują się do niezapisanych pozycji [?].
- Bity czytane z bajtów **od najstarszego (MSB first)**; nowy bajt pobierany, gdy maska wynosi `0x80` [V].
- Pętla: czytaj 1 bit flagi:
  - `1` → **literał**: kolejne 8 bity = bajt; zapis do wyjścia i do okna [V];
  - `0` → **kopia**: 13 bitów = pozycja w oknie (`0x1000` jako maska startowa → 13 bitów), **pozycja 0 = koniec danych**; potem 4 bity = `len−3` (długość `4 bity + 3`, czyli 3–18 bajtów) [V]. Kopiowanie bajt po bajcie z okna (`(poz + i) & 0x1FFF`), każdy bajt zapisany na wyjście i z powrotem do okna [V].
- To klasyczny LZSS (Okumura) z oknem 8192 B, F = 18, próg 2 [I].
  - **Weryfikacja [V] (odczyt 0x80010EF0–0x8001107C):** okno = bufor kołowy 0x2000 = **8192 B na stosie** (`addiu sp,−0x2000`), indeks maskowany `& 0x1FFF`, zapis zaczyna się od pozycji **1**. Strumień czytany bitowo od najstarszego bitu (maska 0x80). Bit flagi = 1 → **literał** (8 bitów → bajt do wyjścia i do okna); 0 → **dopasowanie**: 13 bitów = **bezwzględna pozycja w oknie** (nie odległość), pozycja 0 = **koniec danych** (0x80010FD0), potem 4 bity `r`, kopiowanych jest `r + 3` bajtów (pętla do `i > r+2`) → długość 3…18, czyli próg 2 i F = 18 – zgodne z podanymi parametrami. Okno nie jest zerowane (zawartość początkowa stosu jest nieokreślona), więc poprawne dane nie mogą się do niego odwoływać przed zapisem [I].

## Zastosowania dla portu i modyfikacji [I]
- **Edycja zasobów (tekstury, font, dane toru)**: trzeba je odtworzyć dekoderem powyżej, zmodyfikować i skompresować z powrotem **tym samym formatem** (kompresor LZSS 13/4-bitowy, MSB-first, koniec = pozycja 0); rozmiary w nagłówkach plików WAD zmieniają się – patrz `WadOpen` (`80019010`, doc 04).
- Port: dekompresor jest częścią zrekompilowanego kodu (N64Recomp) – działa bez zmian; ma bufor 8 KB na stosie (dla stosu hosta: 8 KB, bez znaczenia).
- Wydajność: ładowanie poziomów dekompresuje wiele danych bajt po bajcie – ewentualne przyspieszenie ładowania w porcie (hook natywnego LZSS) jest możliwe, bez zmiany wyniku [I].
- [?] Nieustalone: nagłówki plików (rozmiar po rozpakowaniu), układ WAD (tablica plików) – szczegóły w `WadOpen`/`StreamBegin` (doc 04), jeszcze nieczytane w tej serii.
