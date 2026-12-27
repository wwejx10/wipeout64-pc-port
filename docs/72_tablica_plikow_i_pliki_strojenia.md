# 72. Tablica plików w RAM i pliki strojenia (59, 60)

Legenda: [V] zweryfikowane w asemblerze/ROM, [I] wniosek, [?] nieustalone.

## Funkcje dostępu do plików (Init/files.c) [V]
- `func_8000ED50` (**FilesInit**): liczy wpisy tablicy offsetów (`0x8008A854`, u32 BE) do wartości wartownika `0x3E8F10` (63 pliki), zapisuje liczbę w `0x80095A50` (lui 0x8009 −0x57B0), alokuje `(n+1)×8` B (`files.c`, linia 0xE6) i wypełnia tablicę wpisów `{u32 offset + 0xB03CDF10, u32 rozmiar = next − this}` pod `*(0x800A−0x6638)=0x800999C8`; ostatni wpis = {0,0}. Następnie `8000EF48(0x27F80)` znajduje plik pierwszego toru, a w tablicy 7 × 6 słów pod `0x800A−0x66E0 = 0x80099920` zapisuje **kolejne numery plików: tor t ma pliki `idx0+6t … idx0+6t+5`** (zgodne z układem 6 plików na tor: WAD + 5 małych, doc 68) [V]. Wołający: `800661D4` (0x800663C0).
- `func_8000EE90(offset)` = **FileSize**: zwraca rozmiar pliku lub 0 gdy nie znaleziono. `func_8000EED8(offset, dst)` = **FileLoad**: odczyt całego pliku do `dst` przez `80066130` (DMA z ROM), zwraca rozmiar; przy braku pliku wypisuje błąd przez `8007DBD4`/`8000F120` (komunikat „files.c”). [V]
- Wołający FileSize/FileLoad: `80009E70` (Scene/model), `800104DC` TimDecompress (doc 69), `800183B0` (plik wskazany przez tablicę `0x8008A854[idx]`, idx = pole obiektu +0x14), `800349C0` (LoadTexture), `8006F578` (plik 60) i `8006F804` (plik 59) [V].

## Pliki 59 i 60 – tablice strojenia (0x2A0 B = 168 słów u32 BE każda) [V]
Wczytywane **bezwarunkowo** przy inicjalizacji wyścigu w `func_80029790` (kolejne wywołania `8006F804` → plik 59 i `8006F578` → plik 60, 0x800297FC/0x80029804) i kopiowane do globali [V]. **Wartości z plików NADPISUJĄ dane statyczne z ROM (`.data`) – dokumentacja oparta wyłącznie o statyczne dane ROM może być nieaktualna w czasie gry** (patrz „Korekta” niżej).

### Plik 60 (ROM 0x7B3610) – kopiowane są tylko słowa 0–34 [V]
| słowa | cel (RAM) | wartości | opis |
|---|---|---|---|
| 0–15 | `0x80091EA0` | 50,100,20,20,100,40,70,50,20,150,40,20,10,20,30,40 | tabela obrażeń broni (doc 16/53) |
| 16 | `0x80091E9C` | 25 | [?] (pojedyncza wartość) |
| 17–21 | `0x8008A9A0` | 550,660,750,1000,330 | energia bazowa klas (doc 55) |
| 22–26 | `0x8008A9B4` | 50×5 | mnożnik energii/obrażeń statków AI (×0,5) |
| 27–30 | `0x80091EE0` | −10,−20,−30,−40 | naprawa w boksie wg trudności (typ 128) |
| 31–34 | `0x80091EF0` | 50×4 | skalowanie ×0,5 dla AI (typ 128) |
Słowa 35–167 pliku 60 nie są kopiowane przez `8006F578` (to kopia „ogona” z pliku 59 – nieużywana tu) [V]. Wartości pliku 60 = wartości statyczne ROM (zgodne) [V].

### Plik 59 (ROM 0x7B3370) – wszystkie 168 słów kopiowane [V]
| słowa | cel (RAM) | rozmiar | wartości początkowe z pliku |
|---|---|---|---|
| 0–7 | `0x8008AAC8` | 8 | 65,115,100,70,100,75,120,120 |
| 8–15 | `0x8008AAE8` | 8 | 65,135,100,90,110,65,180,130 |
| 16–23 | `0x8008AB08` | 8 | 120,230,150,105,120,90,185,160 |
| 24–31 | `0x8008AB28` | 8 | 150,260,165,130,180,120,170,160 |
| 32–46 | `0x8008AC68` | 15 | 1900,2100,2300,1820,2020,2220,1940,2140,2340,1980,2180,2380,1860,2060,2260 |
| 47–61 | `0x8008ACE0` | 15 | 2910…3180 |
| 62–76 | `0x8008AD58` | 15 | 3420…3780 |
| 77–91 | `0x8008ADD0` | 15 | 3900…4350 |
| 92–106 | `0x8008ACA4` | 15 | 38,43,48,36,… |
| 107–121 | `0x8008AD1C` | 15 | 48,53,58,… |
| 122–136 | `0x8008AD94` | 15 | 58,63,68,… |
| 137–151 | `0x8008AE0C` | 15 | 68,73,78,… |
| 152–155 | `0x80091B28` | 4 | 3500,3900,4150,4500 |
| 156–159 | `0x80091B38` | 4 | 100,120,140,350 |
| 160–163 | `0x80091B48` | 4 | 0,700,1350,2200 |
| 164–167 | `0x80091B58` | 4 | 50,250,675,1000 |
Razem 32+120+16 = 168 słów = rozmiar pliku [V]. Znaczenie: tablice 8×4 (`AAC8…AB28`) – 8 wartości na klasę/ statek [?]; tablice 15 słów = 5 zespołów × 3 [I] (wzór rosnący: +30…+120 wzdłuż klas prędkości); `0x80091B28…B58` – tablice 4-elementowe „tempa AI/klas” (doc 29) [I].

### Korekta (ważna) [V]
Dane statyczne ROM i wartości z pliku 59 **różnią się**: np. `0x80091B28`: ROM = `1200,1600,2100,2600`, plik 59 = **`3500,3900,4150,4500`**; `0x80091B38[3]`: 160 → **350**; `0x80091B48`: `1200,1600,2100,2200` → **`0,700,1350,2200`**; `0x80091B58`: `80,140,200,210` → **`50,250,675,1000`**; `0x8008AAC8…AB28` (8×4): np. 90,90,160,160… → 65,115,100,70… . Dokumenty podające wartości z `.data` ROM dla tych tablic (m.in. doc 29: „`D_80091B28[klasa] = 1200, 1600, 2100, 2600`”) opisują wartości początkowe sprzed nadpisania – **w grze obowiązują wartości z pliku 59** [V]. Tablice pliku 60 zgadzają się z ROM (obrażenia, energia – docs 16/53/55 nie wymagają poprawek) [V].
Wskazówka dla portu/balansu: zmiany balansu statków/AI wystarczy robić w plikach 59/60 (wpisy w tablicy plików, doc 68) lub w kopii po wczytaniu – nie w `.data`.

## Co zostało [?]
- Pliki 0–8 (tablice obiektów) i 57, 58, 61, 62: konsumenci identyfikowani przez `800183B0` (indeks → `0x8008A854[idx]`); nie rozpisano, które idx pochodzą skąd.
- `func_80036504` – nadal tylko ogólnie (doc 71).

## Znaczenie tablic pliku 59 – kto je czyta [V w asemblerze, znaczenie [I]]
- **Tablice 15-elementowe (8 sztuk) = parametry per statek (indeks statku 0–14), osobno dla 4 klas prędkości `c` = bajt `[0x800C5B20+8]`/`[t8+8]` (0–3)** – czyta je `func_80012760` (init 15 statków, 0x800135EC–0x800136D4) [V]:
  - `ship+0xBC` (u16) = `tab1[c][statek]` (niski półsłowo słowa): `c=0` → `0x8008AC68`, `c=1` → `0x8008ACE0`, `c=2` → `0x8008AD58`, `c=3` → `0x8008ADD0`; wartości 1820–4800 rosnące z klasą (np. klasa 0: 1900,2100,2300,1820,…; klasa 3: 3900,4150,4450,3800,…) [V];
  - `ship+0xBA` (u16) = `tab2[c][statek]`: `0x8008ACA4`, `0x8008AD1C`, `0x8008AD94`, `0x8008AE0C`; wartości 36–80 [V];
  - Znaczenie: `ship+0x98 = ship+0xBC` gdy licznik `ship+0xB2` = 0 (doc 29/34) → **`+0xBC` = bazowa wartość prędkości/ciągu statku** [I]; `+0xBA` – drugi parametr (36–80, rośnie z klasą: prawdopodobnie przyspieszenie/ sterowność) [?].
  - **KOREKTA po odczycie kodu [V] (`func_80020F30`, 0x800210E8–0x800214B8):** opis „`ship+0x98 = ship+0xBC`” był uproszczeniem. Faktycznie: gdy `ship+0xB2 > 0`, licznik maleje o 1 na krok i `+0x98` jest liczone osobno (dla wybranego statku dodatkowy składnik z tablic `0x80091B28`/`0x80091BC8`; 0x80021158–0x800213F4). Gdy `ship+0xB2 ≤ 0` (0x80021460), `+0x98` **rośnie stopniowo**: dla `ship+0xC6 == 0` – jeśli `+0x98 ≤ +0xBC`, to `+0x98 += +0xBA` (krok na każdy krok logiki); dla `ship+0xC6 ≠ 0` – jeśli `+0x98 ≤ 2·(+0xBC)`, to `+0x98 += 3·(+0xBA)`. Wniosek [V]: **`+0xBC` = próg/prędkość docelowa, `+0xBA` = przyrost prędkości na krok** (przyspieszenie); nazwy gameplayowe nadal [I].
  - Kolejność statków w tablicy: 3 statki na zespół (0–2 Auricom, 3–5 Feisar, …, jak w docs 13/55) – wartości w każdej trójce rosną (np. 1900,2100,2300) [V na danych].
- **Tablice 8×4 (`0x8008AAC8/AAE8/AB08/AB28`)**: czyta `func_80014054` (wołana z `80012760`, 0x8001394C): `ship+0xB2 = (15 − a2) × tab[c][k]`, gdzie `tab = 0x8008AAC8 + c·0x20` (c = klasa prędkości `[a1+8]` 0–3), `k` = bajt `[a1+4]` (0–7), `a2` – argument (kolejność 0–15) [V]. Rola: początkowa wartość licznika `ship+0xB2` (odliczanego w `ShipBehavior_C`, doc 29/34) – prawdopodobnie opóźnienie startu/ kary zależne od pozycji [I]; dla trybów 1–3 (`[a1+8]` osobne gałęzie, c = 1, 2, 3) kod rozgałęzia się dalej wg `0x800B…−0x5FDC` (tryb gry 6, Challenge) [V struktura].
- **Tablice 4-elementowe `0x80091B28/B38/B48/B58`** czyta `func_80020F30` (ShipBehavior_C, doc 29) – „tempo AI wg klasy” [I]; Challenge nadpisuje elementy 2 i 3 tablicy `B28` (6900/5700) [V, doc 29].
- Skutek dla balansu: **zmiana prędkości statków** = zmiana słów 32–46/47–61/62–76/77–91 (`+0xBC`) w pliku 59; po wczytaniu tablice są w RAM pod podanymi adresami [I].
