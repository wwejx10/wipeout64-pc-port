# 82. Funkcje gry dotąd bez opisu (0x80000000–0x8006FFFF): 29 funkcji

Znaczniki: [V] odczytane z kodu (instrukcje i adresy sprawdzone), [I] wniosek (cel domyślny), [?] nieznane. Wołających wyliczono z wygenerowanego kodu. Funkcje z zakresu 0x80070000+ (SDK/audio/pak) opisuje doc 83.

## Matematyka i narzędzia [V]
| Funkcja | Opis |
|---|---|
| `8006A6D4(x,y,z)` | przybliżona długość wektora: z wartości bezwzględnych bierze największą M, średnią S i najmniejszą m i zwraca **M + S/4 + m/4** (dzielenie przez 4 to `sra 2`). Wołana z `8006AA38`. |
| `8006AB80(out, kąt, oś)` | kwaternion (w,x,y,z) z osi i kąta: połowa kąta = `kąt<<15>>16`; `out[0] = cos(połowa)` (`80014C80`), `out[1..3] = oś[0..2]·sin(połowa) >> 12` (`80014C5C`). **`80014C5C` = sin, `80014C80` = cos** [V: tablice w ROM `0x8008AEB0` i `0x8008B6B0` – wartości 0, 2896, 4096, 2896, 0 w indeksach 0/512/1024/1536/2048 (sinus) oraz 4096, 2896, 0 (cosinus); 0x1000 = pełny obrót, wynik ±4096 = ±1,0]. Wołana z `80043F20..80043FFC` (DrawShips: obrót modeli), `8006808C`, `80070B80`. |
| `8006AC20(q, mat3x3)` | kwaternion → macierz obrotu 3×3 (liczby 0x1000 = 1,0; iloczyny `>>11`): standardowe wzory `1−2(y²+z²)`, `2(xy±wz)` itd., zapis halfwordów +0..+0x10. Wołana tuż po `8006AB80` w tych samych miejscach. [V] |
| `80064B00(kąt)` | klasyfikacja kąta (u16, 0x1000 = pełny obrót): **1** gdy kąt w [−0x200, 0x200), **4** w [0x200, 0x600), **2** w [−0x600, −0x200), w pozostałych przypadkach **8**. Wołana z `80064B8C`, `80065230`, `800658D0` (ten sam schemat czterech sektorów co wybór kierunku rysowania toru, doc 79) [V mapa, I nazwy kierunków]. |
| `8006EF10(i)`, `8006EF2C(i)` | akcesory tablic: zwracają `[0x80096A80 + 4i]` i `[0x80096AA8 + 4i]` (słowa). Wołane z `800308E8/F4`, `8005D7C4/924/968`. [V] |

## Kamera, rysowanie, cząsteczki [V]
| Funkcja | Opis |
|---|---|
| `80049760(widok)` | **drżenie kamery**: jeżeli licznik `[0x8009203C + 4·widok] > 0`, do pozycji kamery widoku (`0x800CBAF0 + 0x1C·widok`) +0x14 i +0x1C dodaje losowe przesunięcie (`func_8001CFAC` modulo licznik, przesunięte o licznik/2) i zmniejsza licznik o 1. Wołana z `8004A9D0/AABC/ABA8/AC98` (RaceRender, raz na widok). Licznik maleje co wywołanie → na 60 FPS drżenie trwałoby krócej, jeśli wołana co klatkę renderu [I; do sprawdzenia, czy wołana na klatce pomijanej]. |
| `8004E938(obiekt, widok)` | ustawia tablice widoków: `[0x80092194+4·widok]=obiekt`, `[0x80092208+…]=obiekt→+0x30→+0x14`, `[0x80092210+…]=…→+0x18`, `[0x80092218+…]=…→+0x1C`; potem `8004E464(widok,1)`. Wołana z `8000A3B4/A3DC`. [V] |
| `80050F10(dl)` | buduje fragment listy RDP: pełnoekranowy prostokąt **320×240** (`0x140`, `0xF0`) z trybem wypełnienia i `func_8005960C(0xA,8,…)`; wołana z `80035344` i `8005B5B8` [V stałe; I: wypełnienie/ściemnianie ekranu]. |
| `80066A10(tab, n, poz, skala)` | inicjalizacja `n` cząsteczek: pozycja = `poz` + losowo ±0x100 (maska 0x1FF), prędkości obrotu z losowych bitów (`& 7`), pole +0x18 = 8…15, +0x24 = 2, +0x25 = 0; wołana z `8004EE44`. Rekord cząsteczki ma 0xA8 B. [V] |
| `80066B54(tab)` | zeruje 256 rekordów cząsteczek (po 0xA8 B): pola +0, +4, +8, +0x18, +0x1C, +0x1E, +0x20, +0x24, +0x25. Wołana z `800664CC`. [V] Zob. doc 60 (pule cząsteczek). |

## Tor i statek [V]
| Funkcja | Opis |
|---|---|
| `8001C820(statek)` | **najbliższy węzeł toru**: z węzła `ship+8` przeszukuje do 6 sąsiadów w obu kierunkach (`+4` poprzedni, `+8` następny; flagi sekcji +0x96 bit 0x10/0x8 sterują rozgałęzieniami) i wybiera węzeł o najmniejszej kwadratowej odległości od pozycji statku (`+0x44`, `+0x48>>2`, `+0x4C` vs węzeł `+0xC/+0x10/+0x14`). Zapisuje węzeł w `ship+8`, ustawia `ship+0x10 |= 0x10`, gdy odległość² ≥ 0xE75 (3701), w przeciwnym razie czyści bit. Zwraca odległość². Wołana z `8001F1D4` i `80020C6C` (fizyka statku). |
| `80019F54()` | wywołuje `80019CE0`, a jego wynik zapisuje przez `80014D94` i `80014DBC` do `0x800AAE44` i `0x800AAE30`. Wołana z `80011354`, `8001ED7C`, `80029170`, `80029564`, `8004F1C4`. [V] |
| `800192F8(lista)` | pobiera kolejny wpis listy (`lista→+6` = indeks u16, wpis w `+8+4i` i `+0x108+4i`), wywołuje `8000EF94(lista→+0, …)` i zwiększa indeks. Wołana z siedmiu miejsc (m.in. `80009FB0`, `80015D30`, `80034B2C`). [V struktura; cel I: odtwarzanie kolejnych etapów efektu/skryptu] |
| `8000DB98(obiekt, id)` | przechodzi listę (`+0x24`, liczba `+0x20`), dla każdego elementu wybiera przez tablicę skoków (19 typów) 3–4 halfwordy-identyfikatory zgodne z `id`, zbiera unikalne (do 0x100) i woła `8000DAA4` dla każdego elementu; zwraca liczbę unikalnych. Wołana z `8000AECC`. [V struktura; cel [?]] |

## Menu i zapis (0x8005xxxx) [V struktura, cel I]
| Funkcja | Opis |
|---|---|
| `80052B3C(menu,x,y,…)` | rysuje listę pozycji menu (rekordy po 0x40 B; pomija pozycje z +0x39 ≠ 0), dla każdej `8002CB40` (tekst), na końcu `800518DC`. 24 wołających – to główna funkcja rysowania wpisów menu. |
| `80054878(x)` | rysuje wskazaną pozycję menu na (0x82, 0x3C); wołana z `8005B87C`. |
| `80054E88(typ)` | tablica 7 liczb: typ 1…6 → 0x80710, 0xF0F60, 0x17CCA0, 0x1EACC0, 0x2669E0, 0x2D1DA0; inaczej 0x27F80. Rosnące wartości przypominają przesunięcia w pliku – sens [?]. Wołana z `8005528C`, `800554D4`, `8005571C`, `80055968`. |
| `80054F08`, `80054F84`, `800551AC` | operacje na tablicach pozycji menu (rekordy po 0x2C B; pole +0x28 = stan 0–3, +0x132/+0x131 flagi zbiorcze): ustawiają flagi, gdy wszystkie 6 pozycji ma niezerowy (lub równy 3) stan [V]. |
| `8005694C(tab, i)` | zamienia miejscami dwie 8-bajtowe pary w tabeli (`tab+8i`, `tab+8i+8`). |
| `80059BF0`, `8005A0F8` | kopiują bajt +0x28 siedmiu pozycji dla czterech menu między tablicami menu a bajtami `0x800C5123/512A/5131/5138` (zapis/odczyt stanu) – para `80059BF0` (menu → bajty) i `8005A0F8` (bajty → menu), po czym `80059F58` odtwarza menu. |
| `80059F58()` | odtworzenie stanu czterech menu (po 7 pozycji, `80054F08`, `800551AC`, `80054F84`, `80054FF8`, `800550A8`). |
| `8005A3F4()` | do 3 prób wywołania `80085BA0(&0x800A…, &0x800C…, 0)` (kod paka/kontrolera), zwraca ostatni wynik. Wołana z `8005780C`, `8005A4A4`, `80062D20`, `80063244`. |
| `80066100` | `80078EB0(1)` potem `80008F84` (funkcja pomocnicza, wołana z `8006607C`). |
| `8006DF6C`, `8006E0B0` | obsługa wyboru wśród graczy w menu/bonusach (`D_800A5E2C` i `0x800A9F8C…` jako statki graczy; test `ship+0x10 & 0x40`; dźwięki 0x1A, 0x1B przez `80014D38/800090C0`), wołane z `8004A848` i `8006E290` [V struktura, cel ?]. |

## Do wyjaśnienia [?]
- Dokładne role `8000DB98`, `80054E88`, `8006DF6C`, `8006E0B0`.
- Czy `80049760` jest wołana także na klatce pomijanej (60 FPS) – jeśli tak, drżenie kamery po trafieniu trwa o połowę krócej.
