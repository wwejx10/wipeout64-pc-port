# 69. Formaty wpisów WAD: `.cmp` (skompresowany kontener) i `.tim` (PSX TIM)

Legenda: [V] = zweryfikowane na ROM (skrypt w chmurze, wszystkie wpisy z plików 9, 15, 21, 51, 54, 55, 56) i/lub asemblerem, [I] wniosek, [?] nieustalone.

## `.cmp` – skompresowany zestaw sekcji [V]
- Układ wpisu: `u32 LE n` (liczba sekcji) | `n × u32 LE` rozmiary sekcji po rozpakowaniu | **jeden strumień LZSS** (doc 67) zawierający sekcje kolejno jedna za drugą.
- Kod: `TimDecompress` (`800104DC`, `Tim.c`/`Init.c`) i `StreamRead` (`80010714`) – wczytują wpis do bufora, zamieniają `swap32` pierwszego słowa (`n`, zapis w `*(0x800A−0x4128)` = `0x80095ED8`) i kolejnych `n` rozmiarów, liczą skumulowane offsety sekcji (tablica `0x800AA120` – dla `TimDecompress`, `0x800AA770` – dla `StreamRead`), alokują `Σ rozmiarów + 0x20` bajtów, wywołują `func_80010EF0(src = wpis + 4 + 4n, dst)` i zwalniają bufor wejściowy [V].
- **Weryfikacja:** zdekodowano 58 wpisów `.cmp` z siedmiu plików ROM; w **każdym** długość wyniku = suma rozmiarów sekcji (0 niezgodności) [V]. Przykłady: `mine.cmp` n=1 → 384 B; `wepicon.cmp` n=14 → 17 024 B; `explode.cmp` n=31 → 65 472 B; `cdroid.cmp` n=4 → 10 496 B.
- Wynik to dane sekcji „podzielone” przy ładowaniu (każda sekcja = osobny obiekt/tekstura/rekordy); wskaźniki sekcji = `bufor + skumulowany offset` [V].

## `.tim` – standardowy PSX TIM (bez kompresji) [V]
- Nagłówek: `u32 0x10` (id), `u32 flagi` (**8 = 4 bpp z CLUT**, **9 = 8 bpp z CLUT**), `u32 rozmiar bloku CLUT` (0x2C = 44 B → 16 kolorów, 0x20C = 524 B → 256 kolorów), `u16 x,y,w,h` CLUT (współrzędne VRAM PSX), paleta 15-bitowa **BGR555 LE** (bit 15 = przezroczystość), `u32 rozmiar bloku obrazu`, `u16 x,y,w,h` obrazu (**w w słowach 16-bitowych**), dane pikseli [V]. Rozmiar wpisu = `8 + rozmiar CLUT + rozmiar obrazu` – zgodne dla wszystkich 8 zbadanych plików (`spbile2`, `thrust`, `energy`, `revs`, `link`, `pilot`, `wofont`, `chrome`) [V].
- Przykład: `wofont.tim` (1024 B): 4 bpp, CLUT 16 kolorów, obraz `20×24` słów = **80×24 px** (czcionka „wo” – WipEout) [V]; `chrome.tim`: 8 bpp, 256 kolorów, `32×64` słów = 64×64 px [V].
- Dekoder w grze: `TimDecode` (`8000FE28`, `Init.c`) – alokuje `texture alloc` / `Palette alloc` / `newTex`, konwertuje piksele PSX (4/8 bpp + paleta BGR555) do formatu tekstur N64 (TMEM) przy ładowaniu; wołany z `StreamBegin` (`8000FB74`), `LoadTexture`, `80034AE0` [V]. Szczegóły konwersji (kolejność nibbli, zamiana palety na RGBA5551) – wywołuje `80009CE8` (zamiana nibbli), `80010454`, `80010988` [I].

## Zastosowania [I]
- **Podmiana tekstur/czcionek**: `.tim` można edytować zwykłymi narzędziami PSX TIM (zmieniając tylko piksele i paletę bez zmiany rozmiaru); `.cmp` wymaga: rozpakowania LZSS → edycji sekcji → kompresji LZSS (13/4 bit, doc 67) → przebudowy wpisu i tablicy WAD (rozmiary +0x10/+0x14 rekordu, doc 68) i tablicy plików (offsety, doc 68).
- Czcionki: `wofont.tim` (80×24 px, 4 bpp) + `12ptfnt.cmp`, `8ptfnt.cmp`, `16ptfnt.cmp`, `techfont.cmp` (plik 54) – rozpakowywać `.cmp` do podglądu (doc 66: glify `uSprite` 24 B budowane przy ładowaniu).
- Port: format PSX-owy jest konwertowany w kodzie gry przy ładowaniu – przy rekompilacji bez zmian.
- [?] Zawartość sekcji `.cmp` (co zawiera każda sekcja – tekstury 16/32 bpp, rekordy sprite’ów, animacje) – do rozpoznania przy konkretnej edycji; `.prm` (modele PRM, `LoadPrm`, doc 62) są w WAD **bez** kompresji.
