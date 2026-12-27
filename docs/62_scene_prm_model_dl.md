# 62. Scene.c – ładowanie modeli PRM i budowa display listy (`func_8000E2E4`, `func_8000DAA4`, `func_8000E990`)

Legenda: [V] z asemblera i ROM, [I] wniosek, [?] nieustalone.

## Nazwy z ROM [V]
Napisy w ROM (vram `0x800005C8…`): `"Scene.c"`, `"scene.c:LoadPrm(): Failed to allocate me[mory]"` oraz `"Bad primitive type %x in AdvancePoly \n"` (vram `0x80000894`). Czyli oryginalne nazwy: plik **Scene.c**, funkcje **`LoadPrm`** (format modeli PRM jak w WipEout PSX) i **`AdvancePoly`**.

## `func_8000DAA4` = `AdvancePoly(wsk)` [V]
Czyta `u16 typ = *(wsk)`; `typ−1 < 0x17` (23 typy) → tablica skoków `0x800008C0` ustala rozmiar rekordu wielokąta i zwraca wskaźnik za rekordem: rozmiary 0x10, 0x14, 0x18, 0x1C, 0x1E, 0x20, 0x22, 0x24, 0x28, 0x2A, 0x2C, 0x34, 0x38 bajtów. Typ spoza zakresu: `sprintf` (`func_8007DBD4`) komunikatu „Bad primitive type %x in AdvancePoly” do bufora `0x800A0F40` i `func_8000F120(bufor,2)` (logowanie błędu) [V]. Brak zależności od klatek.

## `func_8000E990(heap, rozmiar, plik*, linia)` – alokator sterty [V]
Alokator z listą bloków: rozmiar zaokrąglany do 16 B; szuka wolnego bloku (pole `+0` = 0) o rozmiarze ≥ potrzebnego i najlepszym dopasowaniu; dzieli blok (nagłówek 0x20 B: `+0` zajęty, `+4` rozmiar, `+0xC` wskaźnik na dane, `+0x10` następny, `+0x14` magiczna liczba `0x12345678`, `+0x18` numer linii, `+0x1C` wynik `func_8000EB5C(plik)` – identyfikator nazwy pliku); zmniejsza `heap+8` (wolne bajty). Zwraca wskaźnik na dane lub 0 [V]. Wołający przekazują nazwę pliku i linię (np. `"Scene.c"`, 0x9FE/0xA01) – diagnostyka sterty.

## `func_8000E2E4` = część `LoadPrm` – budowa display listy modelu [V]/[I]
- Wołana z `0x8004F3A8`, `0x80063EC0`, `0x8006448C` (ładowanie modeli obiektów) [V]. Argumenty: `a0` = nagłówek modelu (`+0x10` s16 liczba wierzchołków, `+0x20` liczba wielokątów, `+0x28` wskaźnik na wierzchołki 16 B/wierzchołek), `a3` = tryb (porównywany z kilkoma stałymi), `sp+0x68/0x6C` = wyjścia (wskaźniki na bufor wierzchołków i na display listę) [V].
- Alokuje 2 bufory (`a1 = liczba wierzchołków·16` oraz `(poly·20+0x40)·8` bajtów) w stercie `*(0x800A9610)` [V], kopiuje wierzchołki (pozycje x,y,z `s16`), potem generuje **komendy F3DEX** (RSP) bezpośrednio do pamięci: `0xBA001402/0xBA000C02` (setothermode H), `0xB6/0xB7` (cleargeometrymode/setgeometrymode), `0xBC000002` (movemem/moveword), `0xFD10…` (settimg), `0xF510…` / `0xF2…` (settile/settilesize), `0xE600…`/`0xE700…` (loadsync/pipesync), `0xFC127E24` (setcombine), `0xB900031D/…` (setothermode L), `0x04xx040F` (G_VTX: ładowanie wierzchołków), `0xBF` (G_TRI1), `0xB1` (G_TRI2), `0xB8` (enddl) [V]. Adresy wskaźników w komendach odejmują `0x80000000` (adres fizyczny, segment 0) [V].
- Pętla po wielokątach: `AdvancePoly` → rozmiar rekordu; typy 1–8 → liczba wierzchołków 3 lub 4 (trójkąt/czworokąt rozbijany na 2 trójkąty) [V]/[I].
  - **Weryfikacja częściowa:** [V] tablica skoków `0x80000848` funkcji `func_8000D9F0` (doc 75) grupuje typy wielokątów 1–19 tak, że typy **1, 3, 5, 7** (i 12, 14, 16, 18) nie mają pola tekstury/koloru (zwracają 1 dla `a1 = −1`), a **2, 4, 6, 8** mają je w `+0xA/+0xC/+0xE/+0x10` – wzorzec „nieparzysty = bez tekstury, parzysty = z teksturą” dla typów 1–8. [?] Dokładne przypisanie liczby wierzchołków (3 lub 4) do poszczególnych typów w `AdvancePoly`/`func_8000E2E4` nie zostało tu odczytane z kodu; zgodność z układem typów PSX (F3/FT3/F4/FT4/G3/GT3/G4/GT4) jest hipotezą [I].
- Efekt: gotowa display lista w RAM – model rysowany później samą komendą G_DL [I].

## Znaczenie dla portu (Linux, poprawki) [I]
- Display listy powstają w pamięci gry w formacie big-endian N64, więc **przy rekompilacji (N64Recomp + RT64) są bez zmian** – nic do przepisywania na Linuxa; endianness obsługuje runtime.
- Alokator sterty (`8000E990`) i `AdvancePoly` są czyste logicznie – bez zależności od sprzętu/klatek; logika modeli działa w ładowaniu poziomu, nie w pętli 60 FPS.
- [?] Nieczytane: pełna logika trybów `a3`, dokładne typy 9–23 w `LoadPrm` (inna funkcja), `func_8000E098`, `func_8000EB5C`.
