# 73. Pliki ROM będące bezpośrednio kontenerami `.cmp` (poza WAD-ami)

Legenda: [V] zweryfikowane (ROM + asembler), [I] wniosek, [?] nieustalone. Format `.cmp` – doc 69, tablica plików – doc 68/72.

## Odkrycie [V]
Nie wszystkie 63 pliki ROM są WAD-ami (doc 68/70). Pliki **52, 53, 57, 58, 61, 62** mają bezpośrednio format `.cmp` (`u32 LE n | n × u32 LE rozmiary | strumień LZSS`) i są ładowane funkcją `TimDecompress` (`800104DC`, doc 69) z argumentem = offset pliku (jak `8000EF48`). Wszystkie 6 plików zdekodowano dekoderem z doc 67 – długość wyniku = suma rozmiarów sekcji (0 niezgodności) [V]. Pliki 59, 60 – tablice strojenia (doc 72, bez kompresji, wczytywane `8000EED8`).

| plik | ROM | rozmiar | sekcji n | suma po rozpakowaniu | rozmiary sekcji | kto ładuje [V] |
|---|---|---|---|---|---|---|
| 52 | 0x7218F0 | 6016 | 10 | 13 896 | 6848, 3808, 1792, 256, 96, 224, … | [?] (nie znaleziono bezpośredniego wołającego; patrz niżej) |
| 53 | 0x723070 | 3632 | 25 | 17 128 | 5×592, 2176, … | `func_80036504` (0x8003665C: `TimDecompress(0x355160)`) |
| 57 | 0x7A9340 | 30 256 | 80 | 120 320 | 1504 × 80 | [?] |
| 58 | 0x7B0970 | 10 752 | 80 | 43 520 | 544 × 80 | [?] |
| 61 | 0x7B38B0 | 1056 | 5 | 5 440 | 5 × 1088 | `func_80048124` (0x80048144: `TimDecompress(0x3E59A0)`) – wołana z `80029790` (init wyścigu, 0x800297A8) |
| 62 | 0x7B3CD0 | 12 624 | 12 | 13 056 | 4 × 2112, 2 × 576, … | `func_80048124` (0x80048164: `TimDecompress(0x3E5DC0)`) |

## Interpretacja rozmiarów sekcji [I]
- 1088 = 32×32 (8 bpp) + 64 B palety? ; 2112 = 64×32 + 64 B; 592 = 16×… + paleta – typowe rozmiary tekstur N64 z paletą (po przetworzeniu przez `TimDecode`); 80 sekcji × 1504 B (plik 57) i 80 × 544 B (plik 58) = zestawy klatek animacji (80 klatek) [?]. Nie zweryfikowano zawartości pikseli.
- Plik 53 jest wczytywany razem z WAD 54 (statki, czcionki) w `func_80036504` → razem tworzą zasoby statków/HUD wyścigu [I].

## `func_80036504` – wynik [V]
Wołana tylko z `800661D4` (wejście do wyścigu/menu). Kolejność: (1) `WadOpenB` na pliku 54, (2) `TimDecompress` + `StreamBegin` na pliku 53 (offset 0x355160), (3) zapisy ~66 słów do struktur 0x800C… (0x800C5B20…) [V]. Dalszy opis pól [?].

## Konsumenci pozostałych plików [?]
`StreamRead/StreamBegin` są wołane z wielu miejsc z argumentem w rejestrze (`lw $a0,-0x4478(...)`, `-0x21D8(...)`, `0x5900(...)`) – to wskaźniki do wpisów WAD otwartych wcześniej (doc 70) – a nie numery plików; stąd brak stałych dla plików 0–8, 52, 57, 58. Pliki 0–8 (tablice obiektów) mogą być wczytywane przez indeks z tablicy `0x8008A854[idx]` w `func_800183B0` (idx = pole obiektu `+0x14`) [I].
