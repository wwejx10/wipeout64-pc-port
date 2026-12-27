# 83. Funkcje z zakresu 0x80070000–0x80087FFF bez opisu (SDK, tekst, audio, Controller Pak): 170 funkcji

Znaczniki: [V] wynika z grafu wywołań i instrukcji w wygenerowanym kodzie, [I] wniosek (nazwa/cel), [?] nieznane. Funkcje gry z niższych adresów: doc 82. Ten obszar to w większości kod bibliotek (libultra, libc, audio), a nie logika Wipeout 64.

## Pewne rozpoznania [V]
| Funkcje | Rozpoznanie | Dowód |
|---|---|---|
| `8007E2A0` (1608 B), `8007DB64` (64 B), `8007E8F0` (664 B), `8007EB90` (1384 B), `8007F650`, `8007F750` | **rdzeń `printf`** (formatowanie tekstu): `8007E2A0` przechodzi napis, rozpoznaje `%` (0x25), flagi (wyszukiwanie znaku w tablicy flag przez `8007DB64` = odpowiednik `strchr`), szerokość z cyfr lub `*` (0x2A), precyzję po `.` (0x2E) i wywołuje funkcję wyjściową przez `jalr`; `8007EB90` formatuje liczby zmiennoprzecinkowe (znaki `f` 0x66, `g` 0x67, `G` 0x47) wstawiając `0` i `.` | struktura pętli, stałe ASCII, wołanie przez wskaźnik funkcji |
| `8007DB10` (wołana z `8007EB90`) | kopiowanie bloku (cel, źródło, długość) przy składaniu cyfr [I: odpowiednik `memcpy`] | wołania z trzema argumentami |
| `80085BA0` → `80085E10` (1732 B) → `800864D4`, `80086688`, `80085530`, `8008562C` (1024 B), `800851B0`, `80077E00`, `80077FC0`, `80077F10` | **obsługa Controller Paka / karty SI (libultra `osPfs*`)**: wołają `__osSiRawStartDma`, `__osSiRelAccess`, `osRecvMesg`; wołane tylko z kodu zapisu/wczytania gry (`8005A258`, `8005A314`, `8005A3F4`, `80057528`, `800630C8`) | wołane/wołające |
| `80086870` | zapis rekordu 0x14 B (słowa +0/+4, halfwordy +8/+0xA/+0xC, bajty +0xE/+0xF, halfwordy +0x10/+0x12) z argumentów – inicjalizacja struktury stanu pliku; wołana z 43 miejsc gry [V], nazwa `osPfsFileState`-podobna [I] | kod |
| `80082548`, `80082600`, `80082788`, `80082914`, `800824A0`, `80082DAC` | przygotowanie list RCP/DMA z `osVirtualToPhysical` | wołane z `80082DAC` |
| `8007CB90` | zwraca argument, gdy `80086B50()` i `8007F9A0()` zwracają ten sam wskaźnik (bufor ramki: używa `osViGetCurrentFramebuffer`/`osViGetNextFramebuffer`) | wołania |
| `800700F0` (2240 B) | **budowa wielokątów poświaty/smugi silnika**: argumenty (…, indeks statku `a3` < 15); czyta `ship+0x98/0x9C`, liczbę graczy `0x800C5B30` i statki graczy (`D_800A5E2C`, `0x800A9F8C…`, test `ship+0x10 & 0x40` = tryb kokpitu); emituje komendy RDP/F3DEX (w kodzie widać `0xE7000000` i `0xB1000000`) – wołana tylko z `80071A7C` (w `800719D8`, cel hooka kamery wstecznej, doc 79) | wołający, stałe GBI |

## Klastry [V graf, I rola]
| Zakres | Liczba | Rozmiar | Rola |
|---|---|---|---|
| `80072A4C–80073F34` | ok. 45 | ok. 3 KB | drobne funkcje bez wołających (setery/gettery rejestrów, makra libultra – zastępowane przez runtime) |
| `8007491C–80075534` | 8 | ok. 1,4 KB | pomocnicze audio (wołane z `80073718`, `800733C8`, `80073F90`) |
| `800760A0–80076E60` | 16 | ok. 2,8 KB | audio: bufory, interpolacja, wołane z `80075610`, `80075A24`, `80075FA0` |
| `80077664–80078C20` | 8 | ok. 2,6 KB | SI/DMA, odczyt danych z kontrolera (`80078170` wołana z `80057528`, `800630C8`) |
| `800791B0–8007B160` | ok. 28 | ok. 6 KB | struktury plików Pak: tworzenie/sprawdzanie plików (`80079664` 1048 B używa `osGetCount`, `80079A7C`, `80079C14`, `80079F6C`) [I] |
| `8007C58C–8007D540` | ok. 18 | ok. 1,6 KB | wideo/przerwania (`osSetIntMask`, `osRecvMesg`, `osSendMesg`) |
| `80080B7C–80084300` | ok. 30 | ok. 6 KB | audio syntezator (`80081180` 768 B wołająca 15 funkcji; `80083BC0`, `80083EA0`) – sterowanie głosami [I] |

## Co z tego wynika dla portu
- Funkcje Pak/SI/VI/printf to kod biblioteczny, bez logiki wyścigu. Czy runtime N64ModernRuntime zastępuje je wszystkie, czy część działa jako przekompilowany kod, nie sprawdzano [?] (nie mają wpływu na nasze modyfikacje).
- Jedyna funkcja gry w tym zakresie, która dotyka naszych modyfikacji, to `800700F0` (poświata silnika) – patrz doc 79 (hak na `func_80071E9C` przed `0x80072150` omija jej wywołanie dla własnego statku w kamerze wstecznej).

## Do wyjaśnienia [?]
- Dokładne role ok. 100 drobnych funkcji (<100 B) bez wołających: kandydaci to wrappery makr libultra; nie mają wpływu na logikę gry.
- Pełne mapowanie funkcji audio `80075xxx–80083xxx` na API libultra (`alSynXxx`) – wymagałoby porównania z SDK.
