# 66. Rysowanie tekstu 2D i czcionka (`DrawText` = `func_80035C98`)

Legenda: [V] odczyt asemblera (`0x80035C98–0x80035F18`), [I] wniosek, [?] nieustalone. Nazwa `DrawText` pochodzi z doc 04/05.

## Interfejs [V]
`DrawText(const char *napis a0, s16 x a1, s16 y a2, ?, Gfx *glist (sp+0x10))` → zwraca nowy wskaźnik display listy w `v0` (po zapisie komend). Sprawa `a3` – nie używany do glifów [V]. Wołana z: HUD (`8002D350`), ekran końca (`80030E38`), loader (`80034290`), `gfx2d` (`80034D64`), `DrawButton` (5×), menu [V].

## Algorytm [V]
1. Zapis komend wstępnych: `0xE700…` (pipesync), `0xFCFFFFFF/0xFFFCF279` (setcombine: tekstura × kolor) [V].
2. Pętla po bajtach napisu do `\0`:
   - spacja `0x20` → przesunięcie x o **+3** i brak glifu;
   - `0x00` kończy, zapamiętuje końcowe `y`/pozycję (`a1`) w `0x800ABD58` (`sw` z offsetem −0x42A8 od `0x800B0000`) [V];
   - **litery `A–Z` → indeks glifu `c − 0x41` (0–25)**; **cyfry `0–9` → `c − 0x16` (0x1A–0x23)**;
   - znaki specjalne → indeksy: `:`=0x24, `.`=0x25, `,`=0x26, `[`=0x27, `]`=0x28, `/`=0x29, `'`=0x2A, `?`=0x2B, `-`=0x2C, `+`=0x2D, `%`=0x2E, `!`=0x2F, `#`=0x30, `\`=0x31, `` ` ``=0x32, `"`=0x34, `*`=0x35, `=`=0x36, `@`=0x37 [V];
   - **małe litery i znaki spoza listy nie mają glifów** – indeks `c − 0x41` wychodzi poza zakres glifów liter (np. `a` → 0x20) i rysuje przypadkowy symbol; dlatego cały tekst w grze jest pisany WIELKIMI literami [V]/[I].
   - **Weryfikacja [V] (odczyt 0x80035D00–0x80035E88):** `A–Z` → indeks `c−0x41` (0–25); `0–9` → `c−0x16` (26–35); `:`→0x24, `.`→0x25, `,`→0x26, `[`→0x27, `]`→0x28, `/`→0x29, `'`→0x2A, `?`→0x2B, `-`→0x2C, `+`→0x2D, `%`→0x2E, `!`→0x2F, `#`→0x30, `\`→0x31, `` ` ``→0x32, `"`→0x34, `*`→0x35, `=`→0x36, `@`→0x37 (kod 0x80035DB8–0x80035E84; gałąź spacji 0x33 jest nieosiągalna, bo spacja jest obsłużona wcześniej, 0x80035D04). Znak spoza listy zostawia indeks domyślny `c−0x41`: dla małych liter `a…z` (0x61…0x7A) to **0x20…0x39**, czyli glify cyfr 6–9 i znaków interpunkcyjnych – nie litery. Potwierdza, że małe litery rysują „złe” symbole. Spacja (0x20) jest obsługiwana osobno (przesunięcie), a bajt 0 kończy napis.
3. Glif: komendy `0x09000018` (G_DL?/ładowanie tekstury) z adresem `0x800AD168 + indeks·24` (**tablica 56 rekordów po 24 B** pod `0x800AD168`, czyli `0x800B0000 − 0x2E98`), `0xBE000000 / 0x04000400` i `0xBD000000 | (x<<18 | y·4)` (prostokąt tekstury sprite) [V]. `x` rośnie o **6** na znak; dla glifu 8 (`I`) x jest zmniejszane o 2 (węższa litera) [V].
4. Licznik narysowanych glifów w `0x800AA034` (offset −0x5FCC od `0x800B0000`) zwiększany o 1 na glif [V].

## Konsekwencje dla tłumaczeń i portu [I]
- **Font ma tylko 56 glifów** (A–Z, 0–9 i 20 znaków interpunkcyjnych); **brak polskich i ukraińskich liter** oraz małych liter. Aby dodać nowe znaki trzeba: dodać rekordy glifów (tekstura + rekord 24 B) i rozszerzyć mapowanie w `DrawText` (zmiana kodu gry/hooka – nie robić bez zlecenia).
- Najprostsza strategia tłumaczeń: transliteracja WIELKIMI literami bez diakrytyków (np. „ZYCIE”, „SHVYDKIST” itp.) – zero zmian w kodzie.
- Szerokość znaku stała 6 px (poza `I` = 4, spacja = 3): przy tłumaczeniu uwzględnić długość napisu względem rozmiaru ramek (HUD, menu) [V].
- Rysowanie jest 2D, bez stanu poza licznikiem glifów; działa w RaceRender (60 Hz) bez problemu. Port Linux: bez zależności sprzętowych.
- [?] Dokładne treści glifów (tekstury) i rodzaj komendy `0x09000018` (G_DL adres w RAM) – sprawdzić w danych przy `0x800AD168`, jeśli potrzebna będzie rozbudowa fontu.

## Dopisek – tablica glifów w ROM [V]/[I]
- Komendy `0x09000018`, `0xBE000000`, `0xBD000000` to komendy mikrokodu **sprite 2D (S2DEX: G_SPRITE2D_BASE / SCALEFLIP / DRAW)**, a rekord glifu (24 B) to struktura `uSprite` (wskaźnik na bitmapę, szerokość/wysokość, format itp.) [I – zgodność rozmiaru 24 B i kodów komend].
- Adres tablicy `0x800AD168` (offset ROM segmentu danych `0xADD68` wg `rom = 0x88910 + (vram − 0x80087D10)`) zawiera w pliku ROM **dane wyglądające na losowe (skompresowane)** – wszystkie 56 rekordów niezerowych, ale bez struktury `uSprite` [V]. Wniosek: segment danych jest **dekompresowany/wypełniany w czasie działania** (patrz `Init.c` – „Decompress…”), więc rekordów glifów **nie da się edytować wprost w ROM**; do rozbudowy fontu potrzebny będzie zrzut pamięci po dekompresji (z działającej gry/portu) [I].
