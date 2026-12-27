# 68. Układ danych w ROM: tablica plików (`files.c`) i kontener WAD

Legenda: [V] = odczytane z asemblera i **zweryfikowane na pliku ROM** (skrypt w chmurze, `baserom.z64` Rev 00), [I] wniosek, [?] nieustalone.

## Tablica plików – `files.c` [V]
- **Inicjalizacja:** `func_8000ED50` (`files.c`, assert/alokacja linia `0xE6`) – wołana przy starcie gry.
- **Tablica offsetów w ROM:** `u32` big-endian pod adresem pamięci `0x8008A854`, czyli **offset ROM `0x8B454`** (`0x88910 + (0x8008A854 − 0x80087D10)`), kończona wartością **`0x3E8F10`**. Zawiera **63 pozycje** [V] (`0x0, 0xC0F0, 0xFEE0, 0x165B0, 0x1D740, … 0x3E5DC0, 0x3E8F10`; rosnące).
- Każda pozycja `k` tworzy wpis w tablicy RAM `*(0x800999C8)` (8 B): `+0` = adres magistrali PI **`0xB03CDF10 + offset[k]`** (czyli ROM `0x3CDF10 + offset[k]`), `+4` = rozmiar = `offset[k+1] − offset[k]` [V]. Obszar plików to więc **ROM `0x3CDF10 … 0x3CDF10+0x3E8F10 = 0x7B6E20`** [V].
- `func_8000EF48(id)` szuka wpisu o adresie `id + 0xB03CDF10` (id = offset pliku w obszarze plików) i zwraca **indeks** lub −1; `func_8000EF94(id, dst, offset, długość)` czyta fragment pliku z ROM do `dst` (DMA PI `osPiStartDma`-owe przez `func_80066130`/`80087840`, wyrównanie 8 B, tymczasowy bufor z alokatora `files.c` linia `0x221` gdy adres/offset niewyrównany) [V].
- ROM-owe tabele identyfikatorów plików (np. 7 stałych identyfikatorów inicjalizowanych w `0x800A−0x66E0…` = `0x8009 99 20…`, `id = indeks z 8000EF48(0x27F80)`…) [?].

## Kontener WAD – `WadOpen` (`func_80019010`, `Wadfile.c`) [V]
- Alokacja nagłówka 0x208 B (linia `0x25E`; wariant w `func_80019158` – linia `0x2FE`). `+0` = id pliku; odczyt 2 bajtów (liczba wpisów, **little-endian**, zamiana `func_80009CD4` = swap16) z offsetu 0 pliku → `+4` (`s16`).
- Dla każdego wpisu `i` (liczba wpisów z nagłówka): odczyt **25 bajtów** z offsetu `2 + 25·i` do bufora lokalnego; pola `+0x10` i `+0x14` rekordu (u32 **LE**, zamiana `func_80009CB0` = swap32) – `+0x14` = rozmiar wpisu; zapis: `hdr+0x8+4i = rozmiar`, `hdr+0x108+4i = skumulowany offset`, na końcu do wszystkich offsetów dodawane `2 + 25·liczba` (początek danych) [V]. Pole `hdr+6` = 0 (aktualny wpis).
- **Wniosek:** WAD = `u16 liczba | liczba × rekord 25 B (nazwa/opis 16 B, u32 …, u32 rozmiar, 1 B) | dane kolejnych wpisów jedno za drugim`; wpisy zawierają dane **w formacie LE (z PC/PSX)**, które gra konwertuje bajt po bajcie (`80009CB0/CD4/CE8` = swap32/swap16/zamiana nibbli) [V]/[I].
- [?] Nie wszystkie pliki z tablicy są WAD-ami: bajty początkowe plików 0 i 1 (`28 00 00 00 a0 09…`, `19 00 00 00…`) nie pasują do rekordów 25 B (powtarzające się `0x000009A0`) – to prawdopodobnie inny format (np. tablica rozmiarów/indeks tekstur); plik 2 zaczyna się od napisu ASCII. Nie rozpoznano jeszcze, które identyfikatory trafiają do `WadOpen` i jak wygląda rekord 25 B (nazwa vs flaga kompresji); w razie potrzeby edycji zasobów – do zbadania (zapis `WadOpen(id)` w funkcjach `TrackLoadChunks`, `RaceInit`, `80012374`, `8002A320`).

## Dla modyfikacji i portu [I]
- Dane gry (zasoby) leżą w ROM od `0x3CDF10`; każda zmiana rozmiaru pliku przesuwa kolejne offsety w tablicy `0x8B454` → przy edycji ROM trzeba przebudować tablicę (`offset[k]`) i terminator `0x3E8F10`. Dla portu (N64Recomp) tablica i dekompresja działają bez zmian, bo ROM jest czytany przez emulowany DMA (`osPiStartDma`) [I].
  - **Weryfikacja [V] na ROM (Rev 00):** tablica pod `0x8B454` ma 64 wpisy `u32` BE (63 pliki + terminator), rosnące, pierwszy = `0x0`, ostatni = `0x3E8F10`. Offsety są **względne** do `0x3CDF10`, więc koniec danych to `0x3CDF10 + 0x3E8F10 = 0x7B6E20` (mieści się w ROM 0x800000 B). Dwa pierwsze pliki zaczynają się od `0x3CDF10` i `0x3CDF10 + 0xC0F0`.

## Weryfikacja na ROM (skrypt w chmurze) [V]
Przeanalizowano wszystkie 63 pliki z tablicy (offset ROM = `0x3CDF10 + offset[k]`).
- **Kontener WAD potwierdzony**: nagłówek `u16 LE liczba` + `liczba × 25 B` (`+0` nazwa ASCII 16 B zakończona `\0`, `+0x10` u32 LE rozmiar, `+0x14` u32 LE rozmiar (te same wartości), `+0x18` bajt flag = 0) + dane wpisów kolejno. Rozmiar pliku = `2 + 25·n + Σ rozmiarów` (+ wyrównanie do 8–16 B na końcu, 6–14 B) [V]. Wpisy **nie są kompresowane na poziomie kontenera** (`fl=0`, rozmiar+0x10 = +0x14); dekoder LZSS (doc 67) obsługuje dopiero zawartość `.cmp`/`.tim` (po wewnętrznym nagłówku) [V]/[I]. Dekodowanie LZSS od początku wpisu nie daje sensu → kompresja jest **wewnątrz** formatów plików (`TimDecompress`, `StreamRead`) [V]. Dokładny nagłówek wpisów `.cmp`/`.tim` – nieustalony [?].
- **Układ plików** (indeks `k` w tablicy): 
  - **7 torów × (plik indeksu ~3–5 KB + 4 pliki po 48 B + WAD toru)**: WAD-y torów `9, 15, 21, 27, 33, 39, 45` (14 wpisów: `track.trv` (wierzchołki), `track.trf` (ściany), `track.trs` (sekcje), `track.vew` (widoki), `library.cmp`, `library.ttf`, `sceneSin.cmp`, `sceneMul.cmp`, `sceneCom.cmp`, `sky.cmp`, `sceneSin.prm`, `sceneMul.prm`, `sceneCom.prm`, `sky.prm`); rozmiary WAD toru 0,36–0,57 MB;
  - **pliki 0–8**: tablice/rekordy obiektów po nazwach (`qirex`, `snail`, `underside`, `agcol1`… – nagłówek 16 B nazwa + dane, rozmiary 1–50 KB) [I] (modele statków/obiektów toru);
  - **plik 51** (22 wpisy): tekstury i modele broni/HUD (`spbile2.tim`, `thrust.tim`, `energy.tim`, `revs.tim`, `link.tim`, `pilot.tim`, `wofont.tim` (czcionka), `chrome.tim`, `cdroid.cmp`, `wepicon.cmp`, `mine.*`, `rock.prm`, `miss.prm`, `shld.prm`, `ebolt.prm`, `explode.cmp`, `sroid.*`, `light.*`, `ashbutt.cmp`);
  - **plik 54** (23 wpisy): menu/ekran wyścigu: `pit.*`, `newWeap.cmp`, `12ptfnt.cmp`, `8ptfnt.cmp`, `16ptfnt.cmp`, `techfont.cmp` (**czcionki**), `start.*`, `ships.cmp/prm` (statki), `col.prm`, `f5000.cmp`, `delEnd.cmp`, `shield.prm`, `weap.prm`, `race.prm`, `TT.prm`, `SC.prm`, `weapons.*`, `medals.cmp`, `allMed.prm`;
  - **plik 55** (14 wpisów): `turbSin/turbMul.cmp/prm` (turbo), `steam.cmp`, `lava.cmp`, `fan.cmp`, `flame.cmp`, `bill.cmp`, `slightGO/1/2/3.cmp` (światła startowe), `medal.cmp`;
  - **plik 56** (14 wpisów): ekrany menu: `frntEnd.cmp`, `models.cmp/prm`, `backg.cmp`, `start.cmp`, `volbar.cmp`, `config1–4.cmp`, `class.prm`, `leag.cmp`, `midway.cmp`, `legal2.cmp`;
  - **pliki 57–62**: małe tablice (80/80/5/12 rekordów) – definicje statków/zespołów/torów [?].
- **Czcionki w ROM**: `12ptfnt.cmp`, `8ptfnt.cmp`, `16ptfnt.cmp`, `techfont.cmp` (plik 54) i `wofont.tim` (plik 51) – to źródło glifów (doc 66); do dodania znaków trzeba rozpakować te wpisy [I].
- Skrypt weryfikujący: w chmurze (`/tmp/w/lzss.py` + analiza tablicy `0x8B454`); wyniki powyżej odtwarzalne na `baserom.z64` z `rom = 0x3CDF10 + offset[k]`.
