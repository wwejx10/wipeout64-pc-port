# 58. ShipBehavior_C (`func_80020F30`) – część 0x80021D00–0x80022F28 (zarys)

Legenda: [V] = odczytane z asemblera (zapisy pól statku, wywołania, stałe porównań), [I] = wniosek o roli, [?] = nieustalone. Zarys sporządzono w blokach po ~60 instrukcji (zapisy `ship+…`, wywołania, stałe) – szczegółowa analiza każdej gałęzi nie została wykonana. Część przed 0x80021D00: doc 30/31/34.

## Sekcje [V] / [I]
| Adresy | Zapisy pól statku | Wywołania | Rola [I] |
|---|---|---|---|
| 0x80021D00–0x80021F24 | `+0xC1` (cel broni, indeks statku lub −1) | `PlaySfx(0x12/0x3E/0x1F,0x1FE,0xF,0x100)`, `func_80023588`, `func_80023674` | wybór celu dla broni: dla typów broni 2/5/12 (wybór celu z listy statków wg odległości toru, `ship+0xC1 = wybrany`), komunikaty dźwiękowe zależne od liczby graczy `0x800C5B30` i od tego, czy cel jest graczem |
| 0x80021F28–0x80022024 | `+0xC1` | `func_800372B8(statek, …, ship+0xBE)` ×2, `PlaySfx(0x1E,0x1D6)` | **AI strzela bronią** (`func_800372B8`, hook „AI bez broni” z doc 14 to właśnie ta funkcja); warunek zależny od różnicy pozycji na torze `0x28` (40) i `abs < 4` |
| 0x80022028–0x8002212C | `+0x10` (bit `0x2000`) | `func_80020CF8` (próg energii, doc 55), RNG `func_8001CFAC` | decyzja AI o zjeździe do boksu (pit): bit `0x2000` ustawiany, gdy licznik obrażeń > 50% progu (`max/2`) i warunek `0x80091DE0[klasa prędkości]`/`ship+0xCA`; losowo (`rng & 1`) przy braku jednoznacznego warunku |
| 0x80022130–0x80022228 | `+0x98` (ciąg) | – | ustawienie ciągu AI (próg `4`) |
| 0x8002222C–0x80022320 | – | `func_8001CEC4` | pomiar odległości do innego statku |
| 0x80022424–0x80022514 | `+0x54/58/5C`, `+0x64/68/6C` (prędkość i przyspieszenie 3D) | `func_8001EE08`, `func_800231E8` (pozycja boczna, doc 31) | zastosowanie przyspieszenia do prędkości i pozycji bocznej |
| 0x80022518–0x80022610 | `+0x98`, `+0xF8` | – | ciąg i licznik pomocniczy |
| 0x80022614–0x80022710 | `+0x98`, `+0xA0` (turbo/ciąg, doc 36), próg `0x32` (50) | `func_8001812C`, `func_80026C00` | zachowanie przy punktach toru (doc 31) |
| 0x80022714–0x8002292C | `+0x74/76/78/7A/7C/7E/80` (kąty), `+0x54..+0x6C` | `func_80019F90` (**pierwiastek całkowity**, nie arctan – korekta [V]), `func_80014C30`, `func_8001CF50`, `func_8001812C` | **sterowanie**: wyznaczenie kąta do punktu toru, ograniczenie różnicy do ±0x800, wygładzanie (`>>`) i zapis kątów |

> **Weryfikacja [V] sekcji 0x80022714–0x80022904 (sterowanie):** (1) przyspieszenie `ship+0x64/68/6C` = `((v<<14)/a2 − (v<<6)) >> 8` dla trzech składowych `v` z rekordu `s6` (`+0xA`, `+0xC` itd.), a następnie prędkość `+0x54/58/5C += przyspieszenie`; (2) `s0 = func_80019F90(dx² + dz²)` = **długość pozioma** (pierwiastek całkowity: tablica początkowa + jedna iteracja Newtona, wynik obcięty do 0xFFFF; sprawdzone w 0x80019F90–0x8001A024), `yaw = func_80014C30(dx, dz)` i `pitch = func_80014C30(dy, s0)` (= atan2, wynik 12-bitowy: `sra 20` po `<<16`); (3) zapis do `+0x7A` różnicy docelowego yaw i bieżącego `+0x74` (z korektą ±0x1000 gdy |różnica| > 0x800, kąt najkrótszą drogą), `+0x74 += różnica/16`; analogicznie pitch → `+0x7C`, `+0x76 += różnica/16`; (4) `func_8001CF50(...)` = przesunięcie arytmetyczne w prawo z obcięciem ku zeru (doc 08), używane do wygładzania `+0x7E/+0x78`. Nazwy gameplayowe pól `+0x74…+0x80` (yaw, pitch, przechył) [I].

| 0x80022930–0x80022B2C | `+0x10`, `+0x98` | `func_80026C00`, `func_80024B2C`, `func_80022F28`, `func_8001CEC4`, próg `−0x12C` (wysokość nad torem) | pozycja pionowa, uniki (`func_80022F28`) i kolizje |

> **Weryfikacja [V] 0x80022930–0x80022B2C (dwa bloki; warunki wejścia do każdego nie zostały ustalone [?]):**
> - **Blok 0x80022930–0x80022A1C:** `func_80026C00(sp+0x50…0x5C)` zwraca wysokość `a2` (nad torem); wartość jest ograniczana od dołu do **−0x12C (−300)**, po czym `func_80024B2C(ship, sektor s6, a2)` (popchnięcie/zapamiętanie minimum, zob. wyżej). Następnie liczy iloczyn skalarny `(P_n − P_c) · ship[+0x14,+0x18,+0x1C]`, gdzie `P_c` = punkt bieżącego sektora (`*(ship+8)+0xC/0x10/0x14`), `P_n` = ten sam punkt sektora powiązanego przez `+0x8` sektora. **Wynik ≥ 0 → ustawia bit `0x8` w `ship+0x10`, < 0 → kasuje go.** Bit 0x8 jest czytany m.in. w `func_8001D540` (doc 64). Znaczenie [I]: „statek jedzie zgodnie z kierunkiem toru” (nie sprawdzono, co zawierają `+0x14…+0x1C`).
> - **Blok 0x80022A20–0x80022B2C:** `func_80022F28(…, s6, fp)` (unik, doc 31), potem **`ship+0x98 −= |ship+0x98 · (s16)ship+0x7A| >> 14`** (ciąg maleje proporcjonalnie do skrętu, `+0x7A` = różnica yaw z sekcji wyżej), wektor kierunku `sp+0x40/0x44/0x48` = różnica punktów dwóch sektorów, skalowany do długości `ship+0x98` (dzielenie przez `func_8001CEC4`), `sp+0x44 = 0x1F4` (500, stała pionowa).

| 0x80022B30–0x80022D20 | pozycja `+0x44/48/4C`, prędkość, kąty `+0x76/0x7C/0x7A/0x74` | `func_8001EE08`, `func_80014C30`, RNG | ruch w świecie, odbicie od ścian (jitter RNG) |

> **Weryfikacja [V] 0x80022B30–0x80022E08 (odczyt kodu; nie testowano w grze):**
> - `func_8001EE08(sp+0x60, ship+0x44/0x48/0x4C, …)` liczy z trzech punktów trzy długości (`func_8001CEC4`) i wynik w `sp+0x60…0x68`; dokładny sens [?] (geometria 3 punktów, nie rozpisano całości 0x270 B).
> - Prędkość: `ship+0x64 = sp+0x40 + ((sp+0x60 − ship+0x44) >> 1)`, `ship+0x68 = sp+0x44`, `ship+0x6C = sp+0x48 + ((sp+0x68 − ship+0x4C) >> 1)`; następnie `ship+0x54/0x58/0x5C += ship+0x64/0x68/0x6C`.
> - Pochylenie: `ship+0x7C = −0xC8 − ship+0x76`, `ship+0x76 += (s16)ship+0x7C >> 4`. Yaw: `ship+0x7A = −atan2(sp+0x40, sp+0x48) − ship+0x74` zawinięte do ±0x800 (okres 0x1000), `ship+0x74 += (s16)ship+0x7A >> 4`.
> - Wspólny koniec (0x80022C74, także po bloku z 0x80022A10): tłumienie `ship+0x54/0x58/0x5C −= v >> 3`, położenie `ship+0x44/0x48/0x4C += v >> 6`.
> - **Jeśli `ship+0x10` ma bit 0x8000** (stan paraliżu, zob. doc 13): do położenia X/Y/Z dodawany jest szum `(rand − 0x4000) mod 20` (3 wywołania `func_8001CFAC`), `ship+0xC4` jest zmniejszane o 1 co krok, a gdy ≤ 0 bit 0x8000 jest kasowany i `+0xC4 = 0`; z szansą 1/10 na krok (`rand mod 10 == 0`) ciąg `ship+0x98` jest zmniejszany o połowę. Wartość 0x8C w `+0xC4` ustawia inna funkcja (doc 13).
> - Osobno: gdy `ship+0xC8` (s16) > 0, jest zmniejszane o 1 i `ship+0x9C −= (s16)ship+0x9C >> 2` (×0,75) — sens pola 0xC8/0x9C [?].
> - `func_8001CFAC` = generator losowy [V]: `s = *(0x8008A978); s = (s>>1) ^ (s<<3); zwraca s & 0x7FFF`. `func_8001CF6C(a)` [V]: `a &= 0xFFF; if (a > 0x800) a −= 0x1000;` (normalizacja kąta 12-bit do ok. ±0x800).

| 0x80022D24–0x80022E30 | `+0x10`, **`+0x44/48/4C` (pozycja)**, `+0x98`, `+0x9C`, `+0xC4`, `+0xC8` | RNG ×3 | **losowa korekta pozycji/odbicie po kolizji** lub powrót na tor (zapis pozycji z losowym przesunięciem) [?] |
| 0x80022E34–0x80022F28 | `+0x104`, kąty `+0x74/76/78/7A`, `+0xC6` | `func_8001CF6C` ×3, `PlaySfx`, próg `0x63` (99) | przełączenie trybu (zapis wskaźnika `+0x104` i licznika `+0xC6`, jak AutoPilot, doc 48) – zachowanie przy kolizji/wyłączeniu napędu [?] |

> **Weryfikacja [V] 0x80022E34–0x80022F28:** kąty `ship+0x74/0x76/0x78` są normalizowane przez `func_8001CF6C`. Potem, gdy `(s16)ship+0xC6 > 0`: jeśli `*(u16*)(sp_arg+0x4) & 0x8000` (`sp+0x108` = wskaźnik przekazany do funkcji, jego sens [?]) → dźwięk `func_80014D38(0x10, 0xFF, 0xF, 0xF, 0x100)`, callback `ship+0x104 = 0x8002033C` (`func_8002033C`), `+0x7A = 0`, `+0xC6 = 0`; w przeciwnym razie `+0xC6 −= 1`, a gdy dojdzie do 0: jeśli `(u16)(ship+0x78 + 0x31) < 0x63` (kąt w oknie ±0x31) → ten sam callback `0x8002033C` i `+0x7A = 0`, inaczej `+0xC6 = 1` (czeka dalej). Oznacza to przejście statku z `func_80020F30` do `func_8002033C` (dalej: doc 13 – tam też zmniejszany paraliż).


## 60 FPS [I]
`ShipBehavior_C` jest wywoływana przez wskaźnik `ship+0x104` z pętli statków w logice (`RaceUpdate`, tylko klatki aktualizacji – hook „SI wyłączona” doc 14 wchodzi na tym adresie). Zapisy dotyczą wyłącznie tablicy statków (cofanej na klatce skip) i obiektów toru; `PlaySfx`/RNG odpalają się raz na krok 30 Hz → **brak ryzyka 60 FPS** w tej części. Zapis pozycji z RNG (0x80022D24) wykonuje się raz na krok; interpolacja midpoint (doc 35) obsługuje skoki (limit teleportu 0x40000).

## Nieustalone [?]
Dokładne wzory sterowania i ciągu AI (stałe, `sra`), znaczenie `+0xF8`, `+0xC4/+0xC8`, warunki wywołania `func_80022F28`; `func_80023588/23674` (wybór celu) – nieczytane.

## Pogłębienie (wybór celu) [V]/[I]
- `func_80023588(a0=baza tablicy statków, a1=indeks statku)` i `func_80023674(a0, a1)` [V]: oba korzystają z tablicy rankingu (wskaźnik `*(0x800AA02C)` [lui 0x800B −0x5FD4], liczba wpisów = `s16 *(0x8009BC70)` [lui 0x800A −0x4390]; wpis 4 B, `s16` pod `+2` = indeks statku). Znajdują pozycję statku `a1` w rankingu.
- `23588` idzie **w stronę lidera** (pozycja −1, przy 0 zawinięcie do `count−1`) [V], `23674` **w stronę ostatniego** (pozycja +1, zawinięcie do 0) [V]. Pomijają statki z `ship+0xB0 & 0x81000000 ≠ 0` (zniszczone/nieaktywne) [V]; maks. 15 prób, zwracają indeks statku lub −1 [V].
- [I] Dla broni namierzających i AI: `ship+0xC1` = statek przed/za nami w rankingu (0x80021D84–0x80021E00 zapisuje wynik do `+0xC1`). Dla trybów 2–4 graczy (`0x800C5B30`) cel nie może być graczem z `0x800A9F8C/9F90` (porównania z `lw −0x6074/−0x6070` = indeksy graczy 2/3) [V]; poza tym ranking jest odczytywany tylko w RaceUpdate → bez ryzyka 60 FPS.
  - **Weryfikacja [V] (`func_80023588`, odczyt 0x80023588–0x8002366C):** `(a0 = tablica statków, a1 = numer statku)`. Szuka pozycji statku `a1` w tablicy rankingu (wskaźnik pod `0x800AA02C`, wpisy po 4 B, halfword `+2` = numer statku; liczba wpisów (halfword) pod `0x8009BC70`). Następnie bierze wpis o **jedną pozycję wcześniej** (z zawinięciem z 0 na ostatni), pomija statki z bitami `0x81000000` w `ship+0xB0` oraz sam statek `a1` i próbuje tak najwyżej 15 razy; zwraca numer pierwszego pasującego statku albo **−1**. Czyli to „statek bezpośrednio przed nami w rankingu” (`func_80023674` = analogicznie za nami, zob. doc 80). Czy pozycja 0 to lider [I]. Wynik jest zapisywany do `ship+0xC1` w 0x80021E00 (skok z 0x80021DFC) tylko gdy to nie jest statek gracza (porównania z `0x800A5E2C` i, w trybach 2–4 graczy, z `0x800A9F8C/9F90`) [V].
- [?] Nieczytane: `func_80022F28`, `func_80024B2C`, sekcje 0x80022D24–0x80022F28 (zapis pozycji z RNG, `+0x104/+0xC6`) – wciąż do dokładnej analizy.

## Pogłębienie 2 – ogon funkcji 0x80022D24–0x80022F28 [V]
- `func_80022F28(p)` [V]: zeruje 3 słowa `p[0..2]` (wyzerowanie wektora) – nie „uniki”.
- **Drżenie pozycji** (0x80022D24–0x80022DC4) [V]: trzy razy RNG `func_8001CFAC`, `(rng−0x4000)·s0/…` dodawane do `ship+0x44/0x48/0x4C` (pozycja X/Y/Z) → losowe wstrząsy statku. Licznik `ship+0xC4` (u16) maleje o 1 na wywołanie; przy ≤0 zerowany i kasuje bit `0x8000` w `ship+0x10` [V]. [I] stan „statek wstrząsany/uszkodzony”, trwa tyle wywołań, ile ustawiono w `+0xC4` (kroki 30 Hz).
- Losowo (`rng mod 4 == 0`) ciąg `ship+0x98 -= ciąg/2` [V] (I: spowolnienie uszkodzonego statku). Licznik `+0xC8` > 0: maleje o 1, `+0x9C -= (+0xC8>>…)` [V].
- Kąty `+0x74/0x76/0x78` normalizowane przez `func_8001CF6C` [V].
- **Licznik `+0xC6` (AutoPilot, doc 48)** [V]: gdy >0 i przycisk pada (`pad+4 & 0x8000`) wciśnięty → powrót do zwykłego sterowania: `ship+0x104 = 0x8002033C`, `+0x7A=0`, `+0xC6=0`, `PlaySfx(0x10,0xFF,0xF,0x100)`. Bez przycisku: `+0xC6−1`; po dojściu do 0 jeśli `+0x78` (przechył) w zakresie ±0x31 → `+0x104=0x8002033C`, `+0x7A=0` (koniec AutoPilota), inaczej `+0xC6=1` (czekaj na wyrównanie) [V].
- 60 FPS: licznik `+0xC4/+0xC6/+0xC8` są polami statku (cofane na klatce skip, zmieniane tylko w update) → trwają tyle samo czasu co oryginał; RNG i PlaySfx raz na krok logiki [I].

## Pogłębienie 3 – `func_80024B2C` i `ship+0xAC` [V]
- `func_80024B2C(ship a0, wektor a1, int a2)` [V]: zapamiętuje minimum `a2` w `*(0x80091C10)`; dla `a2 ≤ 0` dodaje `(u16 a1[4..6]) >> 19`  do **pozycji** `ship+0x44/48/4C`; dla `0 < a2 < 0x1F` dodaje to samo do **prędkości** `ship+0x54/58/5C` (a2 ≥ 0x1F: nic) [V]. [I] popchnięcie statku (podmuch/odbicie) o kierunku z wektora; wywoływana raz na krok logiki.
- `ship+0xAC` [V]: jedyny zapis pola w całej grze to `0x80023404` w `func_800231E8` (`sh $v0, 0xAC(statek)`, wartość `*(s16*)s2` – ta sama, której znak ustawia/kasuje bit `0x20` w `ship+0x10`; indeks statku·264). Pozostałe trafienia grepa `0xAC($` to stos i struktury audio (`80072CDC/CF4`, `800748E0`). Żaden odczyt pola statku nie znaleziony → **pole zapisywane, nigdy nie czytane** [V na poziomie literału offsetu; dostęp przez obliczony offset niewykluczony – mało prawdopodobny].

---

## Dodatek: `func_8002033C` – aktualizacja statku sterowanego wejściem (weryfikacja kodu, 475 instrukcji)

> Źródło: odczyt kodu wygenerowanego (`func_8002033C`, 0x8002033C–0x80020B04). Nie testowano w grze. Oznaczenia: [V] odczytane z kodu, [I] wniosek, [?] nieznane.

**Sygnatura [V]:** `a0` = baza tablicy statków, `a1`=`s5`, `a2` = indeks statku, `a3`=`s6`, argument na stosie (`sp+0x60`) = wskaźnik na strukturę wejścia gracza (`s3`). Statek = `a0 + idx·0x108` (rozmiar struktury **0x108** [V]: `idx·33·8`). To jest funkcja, do której `func_80020F30` przełącza statek (`ship+0x104 = 0x8002033C`, zob. wyżej). Kto ustawia ją na początku wyścigu – [?] (nie sprawdzono).

**Przebieg [V]:**
1. Jeśli `word[0x800A9EC0 + 4·idx] != −1` → tylko `func_8001DB1C(ship, a1, idx)` i koniec (stan odliczania po zniszczeniu – zob. pkt 9). Jeśli `ship+0xB0 & 0x8000` → koniec.
2. Paraliż: `(s16)ship+0xC4 > 0` → `−1`; `== 0` → kasuje bit `0x8000` w `ship+0x10` (miejsce zmniejszania znane z doc 13). `*(0x80091E60) = 0`.
3. **Skręt (oś X drążka = bajt ze znakiem `input+0x9`):** martwa strefa = halfword `[1]` tablicy ROM `0x800011D8` = **6** (`00 00 00 06 00 0C 00 12` → 0, 6, 12, 18; użyto tylko wartości 6): jeśli `|x| − 6 ≤ 0` → `x = 0`. Bajt `0x8008A980` (min. 1) = dzielnik. Wartość docelowa `a2 = (−x · ((s16)ship+0xA6 + 0x190) · 2) / dzielnik`. Prędkość kątowa `ship+0x7A` jest zbliżana do `a2` krokiem co najwyżej `ship+0xA4`, a następnie ograniczana do `±ship+0xA6`.
4. **Paraliż (bit 0x8000 w `ship+0x10`):** `ship+0x7A += rand mod 600 − 300` (losowe szarpnięcie). Dodatkowo, gdy bit `0x4` w `ship+0x10` jest ustawiony i statek jest statkiem gracza p (0–3, indeksy w `0x800A5E2C`, `0x800A9F8C…94`, uwzględniana liczba graczy `0x800C5B30`), wywoływane jest `func_80049720(2, p)` – [I] wibracje/Rumble Pak (niezweryfikowane).
5. **Oś Y drążka (`input+0xA`):** `< −0x1E` → `ship+0x7C += 0x1E`; `> 0x1E` (≥0x1F) → `ship+0x7C −= 0x1E` (nachylenie, pole z doc 58 wyżej).
6. `ship+0xE4 == 0x5A (90)`: porównuje `ship+0x9C` z `m = (s16)ship+0x9E >> 3`: `9C < 5m` → nic; `5m ≤ 9C < 6m` → dźwięk 0x27, `ship+0xA0 = 9`, `ship+0x9C = ship+0x9E`; `9C ≥ 6m` → dźwięk 4, `ship+0xC8 = 0xF`. Potem `ship+0xA0` i `ship+0xE4` są zmniejszane o 1, gdy > 0. Sens pól `0xE4/0x9C/0x9E/0xA0` [?] (po zachowaniu: `0x9E` = maksimum, `0x9C` = bieżąca wartość „przepustnicy").
7. **Przepustnica `ship+0x9C`:** gdy `ship+0xB0 & 8` = 0: maksimum `s1` = `ship+0x9E` albo jego ułamek — gdy `word 0x800AA024 == 3` i `byte 0x800C5B7A != 0`, wg wartości 1/2/3 z `halfword` na gracza (`0x800AA0C0`, `0x800AA0D6`, `0x800AA0D8`, `0x800AA0E0`) mnożnik **13/16, 7/8, 15/16**; znaczenie tej tabeli i trybu [?]. Gdy `input+0x2 & 0x4000` (**przycisk B**, N64: A=0x8000, B=0x4000) → `9C += 0x10`, w przeciwnym razie `9C −= 8` gdy `9C ≥ 8`; wynik ograniczony od góry do `s1`. Gdy `ship+0xB0 & 8` ≠ 0: `9C −= 0x40` na krok; gdy ujemne i `ship+0x98 < 0x1388` → `9C = 0` i ustawiany jest znacznik zniszczenia/zakończenia (`s4 = 1`).
8. Paraliż: z szansą 1/20 na krok (`rand mod 20 == 0`) `9C −= 9C>>2`; `ship+0xC8 > 0` → `−1` i `9C −= 9C>>2` (tak samo jak w `func_80020F30`).
9. Wywołania na końcu: `func_8002704C(ship, input)`, `func_800270F4(ship, input, idx)`, **`func_80027228(ship, a3, idx, input)`** (strzał/Rear Lock, zob. doc 79–81), `func_80027514(ship, a3, idx, input)`, `func_8001DB1C(ship, a1, idx)`. Gdy `s4 ≠ 0` i `word 0x800AA088 ≠ 1`: `word[0x800A9EC0+4·idx] = 0x3C` (1 gracz) lub `6` (więcej), `ship+0xB0 |= 4`; jeśli `ship+0x10 & 4` → kasuje ten bit i zapisuje wskaźnik funkcji **0x8001ACAC** do slotu gracza (`0x800A1044` / `0x800A5E18/1C/20`) – **`0x8001ACAC` to handler kamery** (doc 79: sloty `D_800A1044`, `D_800A5E18/1C/20` = wskaźnik trybu kamery gracza), czyli po zniszczeniu statku kamera gracza wraca do handlera `8001ACAC` [V: wskaźnik zapisany; funkcję opisuje doc 79].

**Kto ustawia/czyta callback `0x8002033C` [V] (grep po `lui 0x8002` + `addiu 0x33C`):** zapis do `ship+0x104` w `func_8001FF04` (0x80020064–70), `func_80027B20` (0x80027F6C–70), `func_800339C0` (0x80033E48; tam też `ship+0xC6 = 0`) oraz w kodzie pod 0x8006EBF8 (obszar menu/wyścigu 0x8006xxxx, nazwa funkcji nie sprawdzona [?]); `func_8002D350` (0x8002E0C0) tylko **porównuje** `ship+0x104` z tą wartością (rozróżnia statek sterowany od innych). Nie sprawdzono, który z tych zapisów działa na początku wyścigu [?].

**Funkcje wywoływane z `func_8002033C` (odczyt kodu [V], znaczenia przycisków wg układu bitów N64 w słowie wejścia — mapowanie gry nie sprawdzone [?]):**
- `func_8002704C(ship, input)`: `ship+0x94` rośnie o 0x20 na krok, gdy ustawiony bit **0x800** słowa `input+2`, w przeciwnym razie maleje o 0x20; `ship+0x96` tak samo dla bitu **0x400**; obie wartości ograniczone do **0…0x100**. **Czytane w `func_8001DB1C` [V]** (0x8001DF40, 0x8001E460, 0x8001E628, 0x8001E938): (a) `ship+0x74 (yaw) += ((s16)ship+0x94 − (s16)ship+0x96) >> 3) · ship+0x98 >> 15` – **różnica wartości skręca statek proporcjonalnie do prędkości**; (b) w obliczeniu przyspieszenia (`0x8001DF40–0x8001DF90`) dzielnik to `ship+0xAA + (((u16)ship+0x94 + (u16)ship+0x96) << 16 >> 18)` (suma wartości zwiększa dzielnik w `ship+0x64 = (cel − ship+0x54) / dzielnik`). To zachowanie odpowiada **hamulcom aerodynamicznym (airbrake) lewy/prawy** [I – nazwa; zachowanie [V]]. Przycisk 0x800/0x400 w układzie N64 to D-góra/D-dół, więc przypisanie do L/R jest przez mapowanie gry [?].
- `func_800270F4(ship, input, idx)`: reaguje na bit **0x1000** słowa `input+4` (jednorazowe naciśnięcie [I]): przełącza bit `0x4` w `ship+0x10` i zapisuje w slocie kamery gracza (`0x800A1044`, `0x800A5E18/1C/20`) wskaźnik **`0x8001AF88`** (handler „stały", doc 79), gdy bit był skasowany, lub **`0x8001ACAC`**, gdy był ustawiony (i wtedy kasuje bit). Czyli to **przełącznik widoku kamery gracza** [V kod; sens opisany w doc 79].
- `func_80027514(ship, a1, idx, input)`: gdy bit **0x8000** w `input+4` i `ship+0xBE ≠ 0`: dźwięk `func_80014D38(0x10, 0xFF, 0xF, 0xF, 0x100)`, przy `ship+0xBE == 0x11` zeruje słowo `0x80091E78`, przy `0x10` zeruje `0x80091E7C`, po czym `ship+0xBE = 0`; niezależnie od tego, gdy bajt `0x80091C24 ≠ 0`, woła `func_80043A08(word 0x800AA0A4, word 0x800A5E2C)` (sens [?]). Znaczenie `ship+0xBE` (wartości 0x10/0x11) [?] — nie sprawdzono.

---

## Dodatek: `func_8001DB1C` – fizyka statku (1016 instrukcji; analiza w toku)

> Wołana z `func_8002033C` (po `func_80027514`) i ze `func_8001DB1C`-owych miejsc opisanych w doc 64. Argumenty: `a0` = statek, `a1` = `s4`, `a2` = indeks. Odczyt kodu, bez testów w grze. **Opisano na razie początek (0x8001DB1C–0x8001DD38) i miejsca użycia `+0x94/+0x96`; reszta [?].**

**Blok 0x8001DB1C–0x8001DC70 [V]:**
- Mnożnik `m` zależny od `(s16)ship+0xA0` (licznik ustawiany na 9 przy zdarzeniu z dźwiękiem 0x27 w `func_8002033C`): `A0 == 0` → `m = 1`; `A0 ∈ {1,2}` → `m = 3`; `A0 ≥ 3` → `m = 6`.
- Wektor ciągu: `ship+0x84/0x88/0x8C = ((ship+0x14/0x18/0x1C) · m · (s16)ship+0x9C) >> 6`.
- `s1 = 2 · func_8001CEC4(ship+0x54 >> 1, ship+0x58 >> 1, ship+0x5C >> 1)` (długość wektora prędkości/2·2); jeśli `(s16)ship+0xC6 == 0` → `ship+0x98 = s1 >> 1` (czyli **`ship+0x98` = długość wektora prędkości `+0x54/58/5C`**, gdy `+0xC6 == 0`; wartość zgodna z użyciem w `func_80020F30`).
- `sp+0x40/0x44/0x48 = (s1 · ship+0x14/0x18/0x1C) >> 12` (wektor o długości prędkości w kierunku `+0x14…+0x1C`; `+0x14…+0x1C` wygląda na wektor kierunku o długości ≈ 0x1000 [I]).
- Gdy `*(ship+0x8)` (sekcja toru) ma `+0x96 & 1`: szuka rekordu o bicie 1 w bajcie `+0xF` (tablica rekordów po 0x14 B, baza `*(*(0x8008A98C)+0x1C)`, indeks `(s16)sekcja+0x8E`), wywołuje `func_8001812C` i `func_80026C00` (wysokość nad torem) – szczegóły kolizji z torem [?].
- Pola `+0x94/+0x96` (hamulce) – zob. dodatek wyżej.

**Blok 0x8001DD38–0x8001DF40 [V] (odczyt; interpretacja pól [?]):**
- `func_80026CD0(rekord, ship+0x44, +0x48, +0x4C)` – gdy zwróci 0: `ship+0x10 |= 0x10`. Jeśli `ship+0x10 & 0x10` → skok do 0x8001E4BC (osobna gałąź), poprzedzony `ship+0xF5 = 0`. [I] bit 0x10 = „statek poza/na granicy toru" – nie sprawdzono.
- Normalna gałąź: znów szuka rekordu sekcji (`+0xF & 1`), woła `func_80024BF4(ship, rekord, a1)`. Następnie, jeśli bajt `rekord+0xF & 0x20`, a `ship+0x10 & 0x20` jest ustawiony (a potem analogicznie dla następnego rekordu i skasowanego bitu), do wektora `ship+0x54/0x58/0x5C` dodawana jest różnica położeń **następna sekcja − bieżąca sekcja** (`*(*(ship+8)+8)+0xC/0x10/0x14` minus `*(ship+8)+0xC/0x10/0x14`). Sens ([I] „przeskok/przesunięcie przy zmianie sekcji") nieznany [?].
- Wybór rekordu: jeśli `ship+0x10 & 0x20` → rekord bieżący, w przeciwnym razie następny (`+0x14`). Potem `func_8001812C(sekcja, rekord, 0, sp+0x60)`, `func_80026C00(sp+0x60…0x6C…)` = wysokość nad torem, ograniczona od dołu do **−0x12C**, i `func_800248D8(ship, rekord, wysokość)` (ten sam schemat co `func_80024B2C` w `func_80020F30`).
- Dalej (0x8001DF40): przyspieszenie z dzielnikiem zależnym od hamulców (zob. wyżej).

**Blok 0x8001DF40–0x8001E20C [V] (odczyt kodu; nazwy fizyczne [I]):**
- Przyspieszenie „wyrównania": `ship+0x64/0x68/0x6C = (sp+0x40/44/48 − ship+0x54/58/5C) / D`, `D = (s16)ship+0xAA + ((u16)ship+0x94 + (u16)ship+0x96) >> 2` (z 16-bitowym przycięciem). Czyli prędkość jest ciągnięta ku wektorowi „prędkość w kierunku dziobu" (z początku funkcji), a **im większa suma hamulców i `+0xAA`, tym wolniej** (dzielnik większy). `+0xAA` – stała statku [?].
- Zmienna `h` = wysokość nad torem z `func_80026C00` (ograniczona od dołu do −0x12C). Dzielnik `s1 = 0x4B (75)`, gdy `h < 0x4B`, w przeciwnym razie zostaje `s1 = 2·|v|` z początku funkcji.
- Wektor `sp+0x30/34/38 = (rekord+0x8/0xA/0xC) << 14 / s1` (3 × `s16` z rekordu sekcji – [I] wektor normalny powierzchni toru), następnie `− (rekord+0x8/0xA/0xC) << 6`, a Y dodatkowo `+ 0x7530 (30000)`. Czyli siła zależna od odległości od toru (odpychanie ~1/s1) minus składnik liniowy, plus stała pionowa 30000 [I: „lewitowanie"; nie testowano].
- Pozycja pionowa: `d = (*(ship+8)+0x10) − ship+0x48` (Y sekcji minus Y statku). Gdy `d ≥ 0x2C1 (705)`: jeśli `(s16)ship+0x82 == 0x6E` → `ship+0x48 = ship+0x48 + 0x50`; jeśli `ship+0x58 < 0` → `ship+0x58 >>= 1`; `ship+0x48 += 0x10`. Do `sp+0x34` dodawane `d << 6`.
- Końcowe przyspieszenie: `ship+0x64/68/6C += (sp+0x30/34/38 + ship+0x84/88/8C) / (s16)ship+0x82` – czyli `ship+0x82` to **dzielnik (masa?)** [I], a `+0x84…0x8C` to wektor ciągu z początku funkcji.
- Reszta (od 0x8001E20C) – zob. blok niżej.

**Blok 0x8001E20C–0x8001E460 [V] (odczyt kodu; nazwy [I]):**
- Trzecia składowa przyspieszenia: `a = (sp+0x38 + ship+0x8C) / (s16)ship+0x82`, `ship+0x6C += a`.
- Prędkość: `ship+0x54 += ship+0x64`, `ship+0x58 += ship+0x68`, `ship+0x5C += ship+0x6C`.
- **Opór:** `T = ((s16)ship+0xA8 · (0x4A − ((s16)(ship+0x94 + ship+0x96) >> 3))) >> 7`; potem każda składowa `v −= v / T` (dzielenie ze znakiem). Im większa suma hamulców, tym mniejszy mnożnik, więc mniejsze `T` i **silniejsze hamowanie** [V obliczenie; zgodne z nazwą „airbrake"].
- **Pozycja:** `ship+0x44/0x48/0x4C += (ship+0x54/0x58/0x5C) >> 6` (`func_8001CF50(v, 6)`).
- **Pochylenie wg toru przed statkiem:** punkt sondy `= pozycja + (ship+0x14/0x18/0x1C >> 5)`; `h2 = func_80026C00(…)`. Gdy `h2 < 0x258 (600)`: `s4 −= h2` i `ship+0x7C += 5 + s4`; w przeciwnym razie `ship+0x7C −= 0x32 (50)`. Na końcu `ship+0x7C −= (s16)ship+0x7C >> 2` (tłumienie ×0,75). Zależność od `byte ship+0xF5` (czytany w tym bloku) – [?]. Czyli `ship+0x7C` jest „docelowym nachyleniem" dobieranym z różnicy wysokości toru (nachylenie/stok) [I].
- Dalej (0x8001E460): różnica `ship+0x94 − ship+0x96` skręca yaw `ship+0x74` (zob. wyżej).

**Blok 0x8001E460–0x8001E4B8 [V] (koniec gałęzi „na torze"):** `ship+0x74 += ((((s16)ship+0x94 − (s16)ship+0x96) >> 3) · ship+0x98) >> 15` (yaw), `ship+0x7E += (s16)ship+0x7A >> 5` (obrót boczny – nazwa pola [?]), potem skok do 0x8001E9C0 z `v0 = (s16)ship+0x7E >> 1` (dalszy ciąg [?]).

**Gałąź „poza torem" 0x8001E4BC–0x8001E738 [V odczyt; nazwy [I]) – wejście, gdy `ship+0x10 & 0x10` (ustawiane przez `func_80026CD0` == 0):**
- Jeśli `ship+0x58 < *(ship+8)+0x10` → szuka rekordu sekcji i woła `func_80024BF4(ship, rekord, a1)`.
- `func_8001EE08(sp+0x70, ship+0x44/48/4C, ship+0x50, [dwa punkty: pozycja bieżącej i następnej sekcji])` zwraca punkt w `sp+0x70…0x78` – **wygląda na najbliższy punkt odcinka między dwiema sekcjami do pozycji statku** [I: dane wejściowe 3 punkty i 3 długości boków; dokładnego algorytmu nie rozpisano]. Wektor `d = punkt − pozycja`; gdy `d.y > 0` → `d.y >>= 7` (X, Z bez zmian), w przeciwnym razie `d.x,y,z <<= 3`; `func_8001CEC4(d)` = odległość.
- Zachowanie po przekroczeniu progu odległości `0x7D01 (32001)` (instrukcja skoku nie była w wydruku – dokładny warunek [?]): `ship+0x104 = 0x80027B20` (`func_80027B20`), `ship+0xE4 = 0x1F4 (500)`, `ship+0x9C = 0`, `word 0x80091C30 = 0x3E8`, `ship+0x10 |= 0x401`, a gdy `word 0x800AA024 == 1` → `halfword 0x800A1126 = 1`. **`func_80027B20` jest też jedną z funkcji, które ustawiają z powrotem callback `0x8002033C` (0x80027F6C)** – [I] to funkcja stanu „poza torem/odrodzenie" statku; jeszcze nieopisana.
- Przyspieszenie w tej gałęzi (0x8001E628+): `D = 4·(ship+0x94 + ship+0x96) + 0x14`, `ship+0x64/68/6C = (sp+0x40/44/48 − ship+0x54/58/5C) / D`, potem jak wyżej korekta Y względem sekcji (`d ≥ 0x2C1`, `ship+0x82 == 0x6E`).

**Dalszy ciąg gałęzi „poza torem" 0x8001E73C–0x8001E934 [V odczyt]:** przyspieszenie `ship+0x64 += ship+0x84 / m`, `ship+0x68 += (ship+0x88 + 0x13880) / m`, `ship+0x6C += ship+0x8C / m` (`m = (s16)ship+0x82`; **stała pionowa 0x13880 = 80000** – w gałęzi „na torze" analogiczna stała w `sp+0x34` to 30000), potem identycznie jak w gałęzi „na torze": prędkość `+= przyspieszenie`, opór `v −= v / T` (`T` jak wyżej, z hamulców i `ship+0xA8`), pozycja `+= v >> 6`. Różnica względem gałęzi „na torze": brak sondy wysokości toru i brak siły od rekordu sekcji.

**Wspólna końcówka 0x8001E934–0x8001EA18+ (do niej skacze też gałąź „na torze" przez 0x8001E9C0) [V odczyt; nazwy pól [?]]:**
- `ship+0x7C = (ship+0x7C − 0x32) − ((ship+0x7C − 0x32) >> 2)` (w gałęzi poza torem: stały spadek −50 i tłumienie ×0,75).
- `ship+0x74 += ((((s16)ship+0x94 − ship+0x96) >> 3) · ship+0x98) >> 15` (yaw z hamulców, jak wyżej); `ship+0x7E += (s16)ship+0x7A >> 5`; potem **`ship+0x7E −= (s16)ship+0x7E >> 1`** (tłumienie ½ na krok).
- `ship+0x74 += (s16)ship+0x7A >> 6`; `ship+0x76 += (s16)ship+0x7C >> 4`; `ship+0x78 += ship+0x7E`, a następnie `ship+0x78 −= (ship+0x78) >> 3` (zob. dalej 0x8001EA18+ – reszta funkcji nie była jeszcze czytana [?]).
- Czyli **kąty** `+0x74` (yaw, wg `+0x7A`), `+0x76` (pitch, wg `+0x7C`), `+0x78` (przechył/roll, wg `+0x7E`) są wygładzane z zaników 1/16…1/64 – zgodnie z użyciem w `func_80020F30` (doc wyżej).

**Koniec `func_8001DB1C` 0x8001EA18–0x8001EC94 [V odczyt; część warunków skoków odfiltrowana w wydruku – oznaczone [?]]:**
- `ship+0x78 −= (ship+0x78 + ship+0x7E) >> 3` (zob. wyżej), potem `ship+0x74/0x76/0x78` normalizowane przez `func_8001CF6C` (zakres ±0x800).
- **Blok „wymuszonego ruchu wzdłuż toru" 0x8001EA94–0x8001EB9C** (warunki wejścia: bit `ship+0x10 & 8` oraz bity `+0x96 & 1` sekcji bieżącej i `*(sekcja+4)` – dokładna logika [?]): `ship+0x76 −= (s16)ship+0x7C >> 4`; cofa ostatni ruch (`ship+0x44/48/4C −= ship+0x54/58/5C >> 6`); ustawia prędkość `ship+0x54/58/5C = 4 · (następna sekcja − bieżąca sekcja)` (po osiach 0xC/0x10/0x14) i znów dodaje `>> 6` do pozycji. Czyli w takim stanie statek jest prowadzony **wzdłuż odcinka toru** z prędkością 4×wektor sekcji [I].
- **Test kierunku 0x8001EBA0–0x8001EC94:** iloczyn skalarny `(następna − bieżąca sekcja) · ship+0x14/0x18/0x1C`; gdy `< 0` (statek skierowany przeciw kierunkowi toru), `ship+0x48 < Y_sekcji + 0x3E8`, `ship+0x10 & 0x10`, oraz bity `+0x96 & 1` sekcji bieżącej i poprzedniej (`+0x4`) – ustawia **ten sam stan co gałąź „poza torem"**: `ship+0x104 = 0x80027B20`, `ship+0xE4 = 0x1F4`, `ship+0x9C = 0`, `word 0x80091C30 = 0x3E8`, `ship+0x10 |= 0x401`. Dla pewności: wyliczone z kodu, niezweryfikowane w grze.
- Wniosek [I]: **`func_80027B20` to funkcja stanu „statek poza torem/zawrócony" (`ship+0xE4` startuje od 500 i maleje o 1 na wywołanie; **limit czasu nie potwierdzony – patrz dodatek „wyjście ze stanu” [?]**)**, po której wraca callback `0x8002033C` (zapis w 0x80027F6C). Do opisu w następnym kroku.

---

## Dodatek: `func_80027B20` – stan „powrót na tor" (282 instrukcje; odczyt kodu, bez testów w grze)

> Callback statku (`ship+0x104`) ustawiany przez `func_8001DB1C` (statek poza torem lub zawrócony, zob. wyżej), wraca do `0x8002033C` po zakończeniu. Argumenty jak w `func_8002033C`: `a0` baza statków, `a1` wskaźnik wejścia gracza, `a2` indeks. Nazwa stanu [I].

**Przebieg [V]:**
1. Wybór bufora celu `a3` zależnie od gracza: `0x800AAF20 / 0x800AAF30 / 0x800AAF40 / 0x800AAF50` (po 16 B, przypisane indeksom graczy 0–3 z `0x800A5E2C`, `0x800A9F8C/90/94`); dla statku nie-gracza `a3` pozostaje nieustawione [?]. `ship+0x10 |= 0x10`.
2. **Przepustnica `ship+0x9C`** jak w `func_8002033C`, ale o krok 0x10 i z docelową wartością zależną od bajtu `input+8` (`(ship+0x9E · input+8) / ~200` – dokładne skalowanie [?]); bit `0x2` w `input+2` wybiera wariant, bit `0x4000` (B) zwiększa. Wynik ograniczony od góry do `ship+0x9E`.
3. **Pierwszy krok stanu (`ship+0xE4 == 0x1F4`)**: cofa `*(ship+8)` (sekcja) o ok. 3 sekcje wstecz (wskaźnik `+4` czterokrotnie, potem `+8`), do 10 prób szukając sekcji z `+0x96 & 1`; zapisuje do `a3[0..2]` środek tej sekcji i następnej (`Y − 0x7D0 = −2000`), zeruje prędkość `ship+0x54/58/5C`, zmniejsza `ship+0xE4`.
4. Gdy `ship+0x10 & 1` (ustawione przez `0x401`): `a3` zbliża się do następnej sekcji o `1/64` różnicy na krok; **prędkość statku = `a3 − pozycja`** (`ship+0x54/58/5C`); `ship+0x7A` = różnica kąta kierunku (atan2 z wektora następna−bieżąca sekcja) względem `ship+0x74`, zawinięta do ±0x800, `ship+0x74 += (s16)ship+0x7A >> 10`, normalizacja `func_8001CF6C`.
5. Każdy krok: prędkość `−= v >> 4` (×15/16), pozycja `+= v >> 5`; `ship+0x76 −= (s16)ship+0x76 >> 3`, `ship+0x78 −= (s16)ship+0x78 >> 5`.
6. **Koniec stanu:** gdy `ship+0x10 & 1` i odległość statku od środka sekcji (`func_8001CEC4(pozycja − sekcja)`) `< 0x640 (1600)` → `ship+0x104 = 0x8002033C`, **`ship+0xE4 = 0x5A (90)`**, `ship+0x10 &= ~0x401`. W `func_8002033C` wartość `ship+0xE4 == 0x5A` uruchamia opisany tam test z dźwiękiem (pkt 6) – [I] to zdarzenie „po odrodzeniu".
- Znaczenie bufora `a3` (0x800AAF20…) [?]: [I] punkt, który statek goni po upadku.

Wniosek: **utrata toru → stan (czas trwania zależy od odległości do punktu docelowego, nie od licznika [V dodatek])  `func_80027B20`, w którym statek wraca do wcześniejszej sekcji, potem odzyskuje sterowanie** [I; nie sprawdzono w grze].

---

## Dodatek: `func_80026C00` i `func_80026CD0` – wysokość nad torem i test pozycji (odczyt kodu)

**`func_80026C00(Px, Py, Pz, _, Qx, Qy, Qz, _, Nx, Ny, Nz)` [V]:** argumenty: punkt P (rejestry `a0–a2`), punkt płaszczyzny Q (stos `sp+0x10/14/18`), wektor normalny N jako trzy `s16` (stos `sp+0x20/22/24`). Wynik: `t = Σ (P−Q)ᵢ·Nᵢ / ( −(Nx²>>12) − (Ny²>>12) − (Nz²>>12) )`; gdy mianownik = 0 → 0. Dla N o długości 0x1000 mianownik = −0x1000, czyli wynik = **−(odległość ze znakiem P od płaszczyzny)** w jednostkach świata (wzdłuż N). Znak zależy od kierunku normalnej – w `func_8002033C`/`func_8001DB1C` wynik jest ograniczany od dołu do −0x12C, co sugeruje, że ujemne wartości = „nad torem" [I; kierunek normalnej w danych toru nie sprawdzony].

**`func_80026CD0(rekord, x, y, z, skala, tryb, sektor)` [V odczyt; sens [?]]:** `P' = P − (rekord+0x8/0xA/0xC (s16, wektor) · skala) >> 12`; 4× `func_8001812C(sektor, rekord[lub rekord+0x14 gdy tryb ≠ 1], selektor 1,2,0,3, bufor)` daje cztery wektory (`sp+0x30…`), z różnic `P' − wektor` budowane są cztery wektory, które łączy parami `func_8001CC94` (wywołań 4, wyniki sumowane); zwraca **1, gdy suma ≥ 0x7531 (30001)**, w przeciwnym razie 0. `func_8001DB1C` ustawia `ship+0x10 |= 0x10` gdy wynik = 0. Sens geometryczny (test „punkt w obrysie sekcji toru") [?] – nie rozpisano `func_8001812C` ani `func_8001CC94`.

**Uzupełnienie [V odczyt kodu; wnioski [I]] – funkcje pomocnicze testu toru:**
- **`func_8001812C(sektor, rekord, k, wyj)` – pobranie wierzchołka ściany toru:** `idx = (s16)*(rekord + 2k)`; `wierzchołek = *(*(0x8008A98C) + 0x10) + idx·0x10`; kopiuje 3 słowa (x, y, z) do `wyj[0..2]`. Wniosek: **rekord ściany (0x14 B) zaczyna się od 4 × `s16` indeksów wierzchołków (bajty 0–7), dalej `s16` normalna (+0x8/+0xA/+0xC), bajt flag `+0xF`**; tablica wierzchołków (po 16 B) leży pod `*(*(0x8008A98C)+0x10)`. (Symbol `func_8001812C` w pliku syms ma rozmiar 0x284, a kod od 0x80018188 to osobny blok FPU — konwersja kolorów z `float`; granice funkcji [?], nie rozpisano.)
- **`func_8001CDA0(a, b)`** = iloczyn skalarny dwóch wektorów 3D (`a·b`, trzy mnożenia i suma) [V].
- **`func_8001CC94(a, b)`** = **kąt między wektorami**: `c = (a·b) / ((|a|·|b|) >> 12)` (przy zerowym mianowniku `c = 0xFFF`), ograniczone do ±0xFFF, wynik = `func_8001CF18(c)` [V].
- **`func_8001CF18(c)`** = arcus cosinus z tablicy `halfword` pod `0x8008FB00` (indeks `|c|`, `c` ∈ ±0xFFF): dla `c ≥ 0` zwraca `tablica[c]`, dla `c < 0` zwraca `0x4000 − tablica[|c|]` [V]. Z tego wynika, że **π = 0x4000**, pełny obrót = **0x8000** (inna jednostka niż 12-bitowe 0x1000 z `func_80014C30`!) [I].
- Wniosek [I]: **`func_80026CD0` to test „czy punkt leży wewnątrz czworokąta ściany toru" metodą sumy kątów**: bierze cztery wektory od punktu do wierzchołków i sumuje 4 kąty między kolejnymi (cyklicznie); dla punktu w środku suma ≈ pełny obrót = 0x8000 (32768); wynik 1 gdy suma ≥ **0x7531 (30001)** (≈ 91,6% obrotu – tolerancja). Statek „poza torem" (`ship+0x10 & 0x10`) = punkt nie leży w żadnej ścianie toru [I].

---

## Dodatek: `func_800248D8(ship, rekord, h)` – reakcja na powierzchnię toru (odczyt kodu)

`h` = wysokość z `func_80026C00` (po ograniczeniu od dołu do −0x12C), `rekord` = ściana toru (normalna `s16` pod `+0x8/+0xA/+0xC`). [V]:
1. `word 0x80091C10 = min(word 0x80091C10, h)` (najniższa wysokość w bieżącym kroku; kto czyta i zeruje [?]).
2. **`h ≤ 0` (statek dotyka/przebija tor):** jeśli `ship` jest statkiem gracza (porównanie z bazą `word 0x800AA0A4` i indeksami `0x800A5E2C`, `0x800A9F8C/90/94` oraz liczbą graczy `0x800C5B30`) → `func_80049738(3, gracz)` ([I] drgania Rumble Pak, bliźniaczo do `func_80049720(2, gracz)` z `func_8002033C`) oraz dźwięk `func_80014D38(0x18, 0xFF, 0xF, 0xF, 0x100)` (SFX 24 – uderzenie o tor [I]). Potem **prędkość `ship+0x54/58/5C −= v >> 3`**, **`+= normalna`** i **`−= (normalna · h) >> 4`** (przy `h < 0` dodaje odpychanie proporcjonalne do głębokości).
3. **`0 < h < 0x1F (31)`:** tylko `prędkość += normalna` (stałe odpychanie od toru, bez dźwięku).
4. `h ≥ 0x1F` → bez zmian.
Wniosek [I]: **to jest „sprężyna" odbijania od powierzchni toru** (lewitowanie + odbicie); dla `h ≤ 0` także dźwięk i wibracje. W `func_80020F30` ta sama funkcja dla AI to `func_80024B2C` (osobna, jeszcze nieopisana).

**`func_80024B2C(ship, rekord, h)` [V odczyt]:** wariant `func_800248D8` używany przez AI (`func_80020F30`). Tak samo `word 0x80091C10 = min(…, h)`. Dla `h ≤ 0`: **pozycja** `ship+0x44/48/4C += (rekord normalna `s16`) >> 3` (przesunięcie pozycji, bez dźwięku i bez zmiany prędkości); dla `0 < h < 0x1F`: **prędkość** `ship+0x54/58/5C += normalna >> 3`; w pozostałych przypadkach brak zmian.

---

## Dodatek: `func_80024BF4(ship, rekord, a2)` (1202 instrukcji; opis w toku – tylko początek)

**Początek 0x80024BF4–0x80024D60 [V odczyt]:**
- Punkty sond: `sp+0x28/2C/30 = pozycja + (ship+0x14/18/1C >> 3)` (punkt przed dziobem), `sp+0x38/3C/40 = pozycja − (ship+0x24/28/2C >> 4) − (ship+0x14/18/1C >> 4)` (punkt z tyłu/z boku; sens wektora `+0x24…0x2C` [?]).
- Wektor odcinka toru `sp+0x48/4C/50 = (następna sekcja − bieżąca sekcja)` (po `+0xC/+0x10/+0x14`), iloczyn skalarny z `ship+0x14/18/1C`: `< 0` → `ship+0x10 &= ~8`, `≥ 0` → `ship+0x10 |= 8` (ta sama flaga kierunku, co w `func_80020F30` – bit `0x8` = „statek zwrócony zgodnie z kierunkiem toru" [I]). `s4 = s0 = 0`, `s1 = 4`.
- Dalsza część (pętle po ścianach rekordów, kolizje z krawędziami toru i innymi statkami?) [?] – do opisu w kolejnych krokach.

**`func_80024BF4` – struktura (0x80024D60–0x80025360) [V odczyt; interpretacja [I]]:**
- Pobiera wierzchołki 0 i 1 rekordu (`func_8001812C`, selektory 0 i 1) i liczy wektor krawędzi `e = V0 − V1`; iloczyn skalarny `(bieżąca sekcja − pozycja) · e` – gdy `≤ 0` → skok do 0x80025630 (inna gałąź, [?]).
- **Pętla po ścianach bieżącej sekcji:** indeks pierwszej ściany `(s16)sekcja+0x8E`, liczba ścian `(s16)sekcja+0x90` (tablica rekordów po 0x14 B, baza `*(*(0x8008A98C)+0x1C)`). Dla każdej ściany z bitem `+0xF & 1`: `ship+0x10 |= 0x20`; jeśli ściana nie jest pierwsza w sekcji i `*(sekcja) == 0` → następna; w przeciwnym razie `h = func_80026C00(punkt sondy `sp+0x28/2C/30` względem ściany)`.
- **`h ≤ 0`** (sonda pod płaszczyzną ściany): jeśli sekcja ma bit `+0x96 & 0x10`, test `func_80026CD0` (punkt w czworokącie, [I] sumą kątów) dla bieżącej ściany, następnej sekcji (`+8`), poprzedniej (`+4`), itd.; gdy trafienie → **`func_8002682C(ship, ściana, −s5, h)`** (reakcja, [?] niezbadana) i `s4 = 1`.
- Następnie ta sama procedura dla drugiego punktu sondy (z tyłu): `sp+0x38/3C/40 = pozycja − (ship+0x24/28/2C >> s7) − (ship+0x14/18/1C >> s7)` (`s7 = s1 = 4`).
- Wywołania w całej funkcji (zliczone w kodzie): `func_80026CD0` ×27, `func_80026060` ×8, `func_80026C00` ×6, `func_800263EC` ×4, `func_8001812C` ×4, `func_8002682C` ×2, `func_80025F30` ×1. **Wniosek [I]:** `func_80024BF4` = „kolizja statku z powierzchnią toru"; wywoływana przez `func_80020F30` (AI) i `func_8001DB1C` (gracz); jej odpowiedziami są `func_8002682C`, `func_80026060`, `func_800263EC`, `func_80025F30` (do opisu [?]).

**`func_8002682C(ship, ściana, a2, h)` – reakcja na uderzenie w ścianę [V odczyt; nazwy [I]]** (wołana z `func_80024BF4` z `a2 = −s5`, gdzie `s5` = iloczyn skalarny kierunku statku i wektora odcinka toru, oraz `h` = wysokość sondy):
- Dla `h < 0`: `v' = prędkość / |h|` (dzielenie osiami), prędkość zerowana i ustawiana na `v' >> 5`. Dla `h ≥ 0` ten krok pomijany.
- **Odbicie:** `prędkość += normalna ściany · 2` (X i Z: `s16 << 1`, Y: `s16 >> 1`), `pozycja += prędkość >> 6` po osiach.
- **Skręt od ściany:** `ship+0x7A ± ((ship+0x98 >> 2) + 0x190)` – znak zależy od `a2` (> 0 → plus).
- Statek gracza (porównanie jak wyżej z `0x800AA0A4` i indeksami graczy): `func_80049738(3, gracz)` + dźwięk 24 (`0x18`) – to samo co w `func_800248D8`. Gdy `ship+0xB0 & 1` → przeszukanie tablicy `0x800C5B20` (`byte +0x10` = liczba wpisów, wskaźniki od `+0x18`), dla trafionego statku `func_80042764(0x81, …)` ×2 (efekt/zdarzenie [?]).
- Dla jednego gracza (`byte 0x800C5B30 == 1`): `func_800664EC(word 0x800AA0C4, 8, punkt przed dziobem (pozycja + kierunek >> 3), prędkość >> 6)` – [I] efekt iskier/pyłu przy uderzeniu (tworzenie obiektu); nie zweryfikowano.

**Kolejne funkcje kolizji [V odczyt kodu]:**
- **Nazwa pliku źródłowego: `collide.c`** [V]: `func_80026060` zawiera asercje (`func_80008C40(napis, nazwa pliku, linia)`) z napisami z ROM: pod `0x80001268` = `collide.c`, pod `0x80001290` = `playerShip` (linia 0x524 = 1316), pod `0x8000129C` = `facePtr` (linia 0x525 = 1317). Czyli sprawdza `ship != NULL` (z nazwą „playerShip") i `face != NULL`. Szczegóły asercji `func_80008C40` [?].
- **`func_80026060(ship, ściana, a2)`:** `prędkość += normalna ściany` (X: `s16`, Y: `s16 >> 1`, Z: `s16`); punkt efektu `sp+0x58/5C/60 = pozycja ± (ship+0x24/28/2C >> 4) − (ship+0x14/18/1C >> 4)` (znak `±` wg `a2 > 0` – prawa/lewa strona); dla statku gracza `halfword 0x800972F4 += 0x64` aż do `0xC8` [?, [I] licznik efektu uderzenia]; `func_80066624` i `func_800664EC(word 0x800AA0C4, 2, punkt, prędkość>>6)` – tworzenie obiektów/efektów (typ 2, [I] iskry), przy jednym graczu (`byte 0x800C5B20+0x10 == 1`); `func_80049738(3, gracz)` dla każdego gracza (drgania, [I]). Wywołań `func_80026060` + `func_800263EC` w kodzie: 12.
- **`func_80025F30(ship)`:** hamowanie i wypchnięcie ze ściany: `v −= 3·(v >> 2)` (zostaje ≈ 1/4 prędkości), pozycja `−= v >> 6` (cofnięcie ruchu), szuka następnego rekordu z `+0xF & 1` i `pozycja += (rekord normalna s16)`.
- **`func_800263EC(ship, ściana, a2, h)`** [V początek, 0x800263EC–0x80026660]: **łagodniejszy wariant `func_8002682C`**: ta sama sekwencja (dla `h < 0` prędkość = `(v/|h|) >> 5`; `prędkość += normalna` z mnożnikiem 2 w X/Z i ½ w Y; `pozycja += prędkość >> 6`), ale kąt skrętu `ship+0x7A ±= (ship+0x98 >> 5) + 0xC8` (zamiast `(>>2) + 0x190`) – słabsze odbicie kątowe. Dalsza część (punkt efektu i wywołania efektów jak w `func_8002682C`) – nie przeczytano do końca [?]. Nazwy plików źródłowych w ROM (collide.c, Dynam.c, Ships.c, Track.c, Race.c, Racefunc.c, hud.c, Particle.c itd., adresy 0x80000538–0x8000441F) są już w doc 03/63; **ten zestaw funkcji należy do `collide.c`/`Dynam.c`** [I – na podstawie nazw w asercjach].

---

## Dodatek: `func_80020F30` – początek (0x80020F30–0x80021200) [V odczyt; interpretacja [?]]

- Argumenty: `a0` baza statków (`sp+0xF8`), `a2` = indeks statku (`fp`), `a3` na stosie (`sp+0x104`). `s1 = a0 + idx·0x108`.
- **Wybór statku odniesienia gracza `sp+0xC6`:** gdy `byte 0x800AA020 == 2`: `sp+0xC6 = halfword 0x800A5E2E`; w pozostałych przypadkach (też dla jednego gracza) `= halfword 0x800A5E2E`; w grze wieloosobowej (`byte 0x800C5B30` = liczba graczy) wybiera spośród graczy ten, dla którego halfword z tablicy `0x800AA0C0 / 0x800AA0D6 / 0x800AA0D8 / 0x800AA0E0` jest **najmniejszy** (porównania `slt`), a `sp+0xC6` = odpowiadający halfword z `0x800A9F8E / 0x800A9F92 / 0x800A9F96` – dokładne znaczenie tych tablic [?] ([I] pozycja w rankingu / odległość – nie sprawdzono).
- **Przeróbka tabeli prędkości dla trybu `word 0x800AA024 == 6`** (nazwa trybu [?]): jeśli `*(0x800C5B34) & 0x00FFFF00 == 0x10600` → `word 0x80091B28+0xC` zostaje tymczasowo `0x1644` (poprzednia wartość w `t1`); jeśli `== 0x10200` → `word 0x80091B28+0x8 = 0x1AF4` (poprzednia wartość w `t1`). Tablica `0x80091B28` ma wpisy po 4 B indeksowane klasą prędkości `D_800A10C0` (zob. doc 72). Sens [?].
- **Gałąź `(s16)ship+0xB2 > 0` (odliczanie):** `ship+0xB2 −= 1`, `ship+0xE4 = 0`; jeśli indeks statku = halfword `0x800AADE0+0x1A` (statek wskazany jako „lider/cel" [?]): liczy w FPU docelową prędkość `f0 = (u16)ship+0xBC + (s16)tabela_0x80091B28[klasa+2] · 32 · float(0x80091BC8[klasa]) · stała(0x80001230)` i porównuje z `(u16)ship+0x98`; analogicznie dla `ship+0xBA` (z tablic `0x80091B38/0x80091BD8`) – to są parametry **przyspieszania/dobijania AI do prędkości docelowej** (zob. doc 72 `+0xBA/+0xBC`); pełny sens wzorów [?] – wymaga dokładnego odczytu FPU (kolejny krok).

**`func_80020F30` 0x80021194–0x800214BC – dobijanie prędkości `ship+0x98` AI [V odczyt FPU; znaczenie tablic [?]]:** (wchodzi się tu, gdy `(s16)ship+0xB2 > 0`, po `ship+0xB2 −= 1`, `ship+0xE4 = 0`).
- Dla czterech wyróżnionych statków o indeksach z halfwordów `0x800AADFA`, `0x800AADF8`, `0x800AADF6`, `0x800AADF4` (kolejno sprawdzane, każdy z własną tablicą float: `0x80091BC8`, `0x80091BA8`, `0x80091B88`, `0x80091B68` – wszystkie indeksowane `4·D_800A10C0` = klasa prędkości) liczone jest `docelowa = (u16)ship+0xBC + (s16)tabela[0x80091B28 + 4·klasa + 2] · 32 · float[klasa] · stała(0x80001230/34/38/3C/40)` (stałe float z ROM, wartości nie odczytane [?]).
- Jeśli `docelowa ≥ (u16)ship+0x98` → `ship+0x98 = ship+0x98 + ship+0xBA + (s16)tabela[0x80091B38 + 4·klasa + 2] · float[0x80091BD8 + …]` (w jednym wariancie z innymi tablicami: `0x80091BB8/0x80091B98/0x80091B78`), z przycięciem do zakresu `u16` (jeśli ≥ stała 0x80001244 → odejmuje ją i ustawia bit 0x80000000 przed obcięciem – typowa konwersja float→uint). Jeśli `docelowa < ship+0x98` → `ship+0x98` pozostaje.
- Dla pozostałych statków (gałąź 0x800213F8): `jeśli ship+0xBC + ((s16)tabela[0x80091B28+4·klasa+2] / 2) < ship+0x98` (stan „już szybciej") → bez zmian, inaczej `ship+0x98 = ship+0x98 + ship+0xBA + (s16)tabela[0x80091B38+4·klasa+2]` (zwiększenie o stałą wartość).
- Gałąź `ship+0xB2 ≤ 0` (0x80021460…0x800214B4): `jeśli ship+0xBC < ship+0x98` → `ship+0x98 += ship+0xBA`; w przeciwnym razie (i przy drugim warunku z `(ship+0xBC << 1)`) `ship+0x98 += 3·ship+0xBA` – dokładne warunki `blez` [?]. Zob. doc 72 (`+0xBA` – przyrost, `+0xBC` – cel).
- Wniosek [I]: **to jest „gumowa nitka" (rubber-band) dla prędkości AI** – wyróżnione statki dostają dodatkowy bonus zależny od klasy prędkości i parametrów tablic w ROM; wartości stałych float i tablic `0x80091B28…0x80091BD8` [?] do odczytania z ROM w kolejnym kroku.

**Wartości stałych i tablic z ROM dla dobijania prędkości AI [V odczyt ROM, pliki baserom.z64]:**
- Stałe float: `0x80001230/38/3C/40 = 0.015625 (1/64)`, `0x80001234/44 = 2147483648.0 (2³¹)` (stała do konwersji float→uint).
- Tablice `s16` (po 4 B na klasę prędkości 0…3; użyte pole `+2`): `0x80091B28` = **1200, 1600, 2100, 2600**; `0x80091B38` = **100, 120, 140, 160**.
- Mnożniki float (klasy 0…3): `0x80091B68 = 0.75, 1, 1, 1`; `0x80091B78 = 1, 1, 1, 1`; `0x80091B88 = 0.5, 0.75, 1, 1`; `0x80091B98 = 0.75, 1, 1, 1`; `0x80091BA8 = 0.25, 0.5, 0.75, 0.75`; `0x80091BB8 = 0.5, 0.75, 1, 1`; `0x80091BC8 = 0, 0.25, 0.75, 0.75`; `0x80091BD8 = 0, 0.5, 0.75, 0.75`.
- Zatem dla wyróżnionego statku: **cel `= ship+0xBC + tab1[klasa] · 32 · m1 / 64 = ship+0xBC + 0,5 · {1200,1600,2100,2600} · m1`**, a przyrost `ship+0x98 += ship+0xBA + {100,120,140,160}[klasa] · m2` (parami `m1`/`m2`: `0x80091BC8`/`0x80091BD8`, `0x80091BA8`/`0x80091BB8`, `0x80091B88`/`0x80091B98`, `0x80091B68`/`0x80091B78` – kolejność tablic jak w kodzie dla statków `0x800AADFA`, `F8`, `F6`, `F4`). Dla pozostałych statków: próg `ship+0xBC + {600,800,1050,1300}[klasa]` i przyrost `ship+0xBA + {100,120,140,160}[klasa]`.
- Wniosek [I]: wyróżnione statki dostają przy klasie 0 premię prędkości 0…450 (mnożnik 0…0,75 · 600), przy klasie 3 do 1300 (mnożnik 0,75…1 · 1300); co oznaczają indeksy `0x800AADF4…FA` (kolejność miejsc względem gracza?) [?].

**Skąd indeksy wyróżnionych statków `0x800AADF4/F6/F8/FA` [V odczyt, interpretacja [I]]:** to elementy tablicy `s16` pod **`0x800AADE0`** (wiersze po 5 elementów `s16`, tj. po 10 B; `0x800AADE0+0x14 = wiersz 2, kolumna 0`, `+0x16/+0x18/+0x1A` = kolumny 1…3), zapisywanej w `func_80012760` (0x80012BFC–0x80012C84, 0x80012CA0–0x80012D14; funkcja ma 1572 instrukcje – inicjalizacja wyścigu/ustawienia statków). W jednym z wariantów (warunki: `byte 0x800C5B30 < 3` i `byte 0x800C5B34 == 1`) tablica jest wypełniana wzorem: `wiersz j: {11−j, 8−j, 2−j, 14−j, 5−j}` dla `j = 0…2`; następnie pętla porównuje wpisy z indeksami statków graczy (`0x800A5E2C`, `0x800A9F8C/90/94`) – żeby pominąć statki graczy [I]. Czyli **cztery „wyróżnione" statki AI to indeksy z wiersza 2 tablicy** (przy tym wariancie: 9, 6, 0, 12); inne warianty tablicy w tej funkcji nie były czytane [?].

---

## Dodatek: `func_80020F30` 0x800214C0–0x80021800 – odległość AI od gracza i poziom „gumowej nitki" [V odczyt; interpretacja [I]]

- **Szukanie rekordu sekcji** bieżącego statku (`s6`, pętla po `+0xF & 1`, jak w `func_8001DB1C`). `ship+0x10 & 0x10` → pominięcie ([?], warunek w kodzie nie rozpisany).
- **Różnica postępu na torze:** `P(statek) = *(u16)(*(0x800A9F9C) + (s16)ship+0xCC · 16)`; `s4 = P(AI) − P(statek odniesienia gracza `sp+0xC6`)`; jeśli ujemne → `s4 += (u16)0x800A10C2` (długość/pętla toru [?]); jeśli `s4 > (u16)0x800A10C2 / 2` → `s4 −= 0x800A10C2` (zawinięcie do ±połowy). Czyli `s4` = **ze znakiem odległość AI od gracza** wzdłuż toru (dodatnia: AI przed graczem) [I].
- Statek bezpośrednio z przodu w rankingu (`func_80023588`): jeśli istnieje i odległość `< 0x20` oraz jego `ship+0xAE` jest mniejsze niż własne → `func_80022FD0(…)` (unik/blokada, doc 31?), w przeciwnym razie `func_80022F38(…, s6, idx)` [?; nie rozpisano obu].
- **Poziom `s5` zależny od `s4` (bramka: `(s4 + 0x4F) < 0xA3` bez znaku, czyli `−79 ≤ s4 ≤ 83`; poza tym zakresem skok do 0x80021C28):** domyślnie `s5 = 100`, nadpisywane kolejno: `s4 ∈ [41,80] → 3`, `[21,40] → 2`, `[13,20] → 1`, `[−8,12] → 0`, `[−20,−9] → −1`, `[−40,−21] → −2`, `[−80,−41] → −3` (zakresy z `sltiu`, `s4` bez znaku 16-bitowo). Czyli dla `s4 ∈ [81, 83]` zostaje wartość domyślna 100 (przedział `[−80]` jest poza bramką, bo bramka zaczyna się od −79), a AI zbliżony do gracza dostaje 0; znaczenie `s5` [?] ([I] wielkość korekty prędkości).
- `s3 = (u16) tabela[0x80091B48 + 4·klasa + 2]` (prędkość bazowa klasy); dla `word 0x800AA024 == 0` lub (`== 3` i `byte 0x800C5B30 == 2`) i klasy 3 — `s3 = 0x834 (2100)` gdy `word 0x800C5B2C == 4`, `0x76C (1900)` gdy `== 6` (dalszy ciąg 0x80021800+ nie rozpisany [?]). Wartości tablicy `0x80091B48` do odczytania z ROM (kolejny krok).
- `sp+0xBE = (u16)ship_gracza+0xAE`.

---

## Dodatek: `func_80020F30` 0x80021800–0x80021C28 – przyspieszanie AI względem gracza [V odczyt; interpretacja [I]; warunki skoków ukryte filtrem → [?]]

Wartości z ROM [V]: `u16` tablica `0x80091B20` = 16000, 18000, 20000, 22000 (indeks = klasa `0x800A10C0`); tablica `0x80091B48` (wpisy 4-bajtowe, brany `u16` z `+2`) = 1200, 1600, 2100, 2200 (klasy 0–3). Uwaga: wcześniejsza wzmianka „2600" dotyczy tablicy `0x80091B28` (inna tablica).

- `s3` = baza z `0x80091B48[klasa]`. Nadpisanie: gdy (`word 0x800AA024 == 0` lub (`== 3` i `byte 0x800C5B30 == 2`)) i klasa == 3: `s3 = 0x834` (2100) gdy `word 0x800C5B2C == 4`, `0x76C` (1900) gdy `== 6` [V; dla innych wartości zostaje tablica].
- `s7 = s3 >> 3` (dzielenie ze znakiem, zaokrąglenie do zera) [V].
- `func_80023674(ships, idx)` porównywane z `sp+0xC6` (statek odniesienia gracza); jeśli równe, to dodatkowo (warunek `half 0x8009BC70 < 4` [?]) dwukrotnie `func_80023588` (kolejni w rankingu) i różnica postępu torowego (jak wyżej); gdy w przedziale 1..19 → `sp+0xCE = 1` [V odczyt, znaczenie [?]].
- Główna bramka: dalej tylko gdy `ship+0xAE < (s16)sp+0xBE` (`sp+0xBE` = `+0xAE` statku gracza; **poprawka:** `+0xAE` NIE jest licznikiem okrążeń – patrz dodatek niżej: to przemieszczenie statku w ostatniej klatce) – inaczej skok do 0x80021C28.
- **Blok A (`s5 == ±2`)**: wymaga `0x80091B20[klasa]/2 < (u16)(statek odniesienia)+0x98` (prędkość gracza przekracza połowę tabeli [V]). Wtedy zależnie od flag `ship+0xB0`: bit 0x10 → `s3/8`, `s7/8`; bit 0x20 → `s3/4`, `s7/4`; bit 0x40 → `s3/2`, `s7/2`. Zapis: `ship+0x98 += ship+0xBA + (s7/dzielnik)` (u16). Warunek poprzedzający `(ship+0xBC + s3/dzielnik) < ship+0x98` rozstrzyga o pominięciu zapisu (kierunek skoku ukryty [?]) – wygląda na ograniczenie od góry: przyspieszaj tylko poniżej celu [I].
- **Blok B (`s5 ∈ {−1,0,1}`)** – ta sama bramka prędkości; dzielniki: bit 0x10 → `/4`, bit 0x20 → `/2`, bit 0x40 → `×1` (pełne `s3`, `s7`) [V odczyt].
- Wniosek [I]: im bliżej gracza (|s5| mniejsze), tym większy dozwolony cel prędkości i przyrost – klasyczna „gumowa nitka"; flagi `ship+0xB0` 0x10/0x20/0x40 to poziomy agresywności AI. Nie testowane w grze [N].

---

## Dodatek: `func_80020F30` 0x80021C28–0x80021FE4 – użycie przedmiotu/broni przez AI [V odczyt; znaczenie [I]; skoki warunkowe częściowo nieoglądane → [?]]

Tu `ship+0xBE` (bajt) to **numer oczekującego przedmiotu/broni** (wcześniej tylko „0x10/0x11 [?]" w `func_80027514` – inna interpretacja pola, do zbadania [?]). Wartości widoczne w kodzie: 1, 2, 3, 5, 12 (0xC).

- Wyjście bez akcji, gdy `ship+0xBE == 0` lub `s5 == 100` (AI poza zasięgiem „gumowej nitki" – patrz wyżej) [V].
- **Ścieżka A** (`ship+0xB0 & 0x30` ≠ 0, czyli flagi 0x10/0x20): dla przedmiotów 1, 2, 5, 12 – `ship+0xC1 = func_80023588(ships, idx)` (statek, który jest tuż przed AI w rankingu [I]); jeśli równy `word 0x800A5E2C` (statek odniesienia gracza) → dla przedmiotu 2: `func_80014D38(0x1F, 0x1FE, 0xF, 0xF, 0x100)`, dla 1: `(0x26, …)`, dla 5: `(0x12, …)`, dla 12: `(0x3E, …)` (wszystkie z tymi samymi pozostałymi argumentami; wygląda na komunikat/ikonę HUD lub dźwięk [?]), następnie `func_800372B8(ship, sp+0x104, idx, item)` = **użycie przedmiotu** [I; nazwa funkcji nieznana [?]]. Dla pozostałych przedmiotów od razu `func_800372B8` bez celu.
- **Ścieżka B** (tylko flaga `0x40`, tylko przedmioty 1, 2, 5): cel wybierany spośród dwóch kandydatów: statek przed AI (`func_80023588`) i statek za AI (`func_80023674`). Jeśli któryś jest statkiem gracza (`0x800A5E2C`) – a w trybie `byte 0x800C5B30 == 2` także statkami z `word 0x800A9F8C`, a w `== 3` z `0x800A9F8C/0x800A9F90` (to prawdopodobnie 2. i 3. gracz w trybie wieloosobowym [I; adresy poprawione z arytmetyki `lui 0x800B + (−0x6074)` = 0x800A9F8C, −0x6070 = 0x800A9F90, −0x606C = 0x800A9F94 [V]]) – wybiera go. W przeciwnym razie wybiera bliższego torowo (mniejszy |Δ postępu|; porównanie `|a|<|b|`, remis → statek przed) [V odczyt].
- Po wyborze: `func_800372B8(...)` jak wyżej. Dla przedmiotu 3 (po wywołaniu): jeśli `s4 ∈ [1,40]` (AI tuż przed graczem) → `func_80014D38(0x1E, 0x1D6, 0xF, 0xF, 0x100)` [V; sens [?]].
- Wniosek [I]: różne flagi `ship+0xB0` oznaczają „osobowość" AI: 0x10/0x20 strzelają tylko do gracza (lub bez celu), 0x40 wybiera najbliższy cel. Mapowanie numerów przedmiotów na nazwy broni – w innym doc, tu nie weryfikowane [N].

---

## Dodatek: `func_80020F30` 0x80021FE4–0x80022300 – węzły rozgałęzień toru i tłumienie prędkości [V odczyt; interpretacja [I]; część warunków [?]]

- **Szukanie rozgałęzienia (0x80021FE4–0x80022130):** start od `sekcja = *(ship+8)`, `s0 = sekcja+4` (poprzednia), potem do 4 kroków `s0 = s0+8` (następna). Dla każdej: `*(s0+0) != -1` (pole `+0` sekcji = wskaźnik na sekcję alternatywną lub −1 [I]) oraz `(u16)(*(s0+0))+0x96 & 0x10` (flaga „jest rozgałęzienie"). Gdy znajdzie:
  - jeśli `s16 (s0+0x98)` równe `s16 ROM[0x80091BE8]` lub `ROM[0x80091BF8]` (wartości tych dwóch halfwordów do odczytu [?]) → `ship+0x10 &= ~0x2000` i wywołanie `func_80020CF8(0x800A-0x4320 = 0x8009BCE0)` [?], dalej porównania z `(u16)0x800A5E30`, `lb 0xCA` i bajtem z tablicy `0x80091DE0[klasa]` → ustawia `ship+0x10 |= 0x2000` (bit 0x2000 = „AI jedzie alternatywną ścieżką" [I]);
  - w przeciwnym razie `func_8001CFAC` (RNG) – dodaje losowość: bit 0x2000 ustawiany z losowym warunkiem (`rand − … == 0`) [V odczyt; dokładne prawdopodobieństwo [?]].
- **Druga pętla (0x80022130–0x80022190):** to samo szukanie, ale kończy się na pierwszej sekcji z flagą 0x10 *i* `ship+0x10 & 0x2000`; wynik w `s0` (docelowa sekcja ścieżki), `s2 = *(s0+8)` (następna po niej).
- **Tłumienie prędkości (0x80022190–0x800221E4):** `ship+0x98 -= |ship+0x98 · (s16)ship+0x7A| >> 14` oraz to samo z `ship+0x7C` (jak w opisie zakrętów wyżej; dwukrotnie, osobno dla każdej osi) [V].
- **Wektor do celu (0x800221E8–0x800222BC):** jeśli którakolwiek z 5 kolejnych sekcji od bieżącej (`+8` kolejno) ma flagę `+0x96 & 1`, wektor `sp+0x40..0x48 = pozycja(+0xC,+0x10,+0x14)` bieżącej minus poprzedniej; w przeciwnym razie `pozycja(s2) − pozycja(s0)`. Potem `func_8001CEC4` (długość) i normalizacja przez dzielenie przez długość z mnożeniem przez `ship+0x98` (z obsługą dzielenia −1/overflow) → kierunek jazdy AI [V odczyt; reszta 0x80022300–0x80022930 nie przeczytana ponownie w tym przebiegu → [?]].
- Kolejny krok: odczyt s16 z ROM `0x80091BE8`, `0x80091BF8`, bajtów `0x80091DE0`, oraz `func_80020CF8`.

---

## Dodatek: odczyty ROM do `func_80020F30` + `func_80020CF8` (współczynnik prędkości statku) [V]

Poprawka adresów (błąd poprzednich akapitów): wskaźnik tablicy postępu toru to `*(0x800A9F9C)` (`lui 0x800B` + (−0x6064)), a indeksy graczy 2–4 to słowa `0x800A9F8C`, `0x800A9F90`, `0x800A9F94`; gracz 1 / odniesienie = `word 0x800A5E2C`.

- ROM: `s16 0x80091BE8 = 31`, `s16 0x80091BF8 = 30`; bajty `0x80091DE0[0..7] = 2,3,4,5,255,255,216,241` (używane w bloku rozgałęzień jako `lb 0xCA(...) < bajt[klasa]` – pierwsze 4 = klasy) [V].
- **`func_80020CF8(a0 = indeks statku)` → `v0` = bazowa prędkość/limit** [V odczyt]:
  - `a1 = a0/3` dla `a0 < 15` (tablica skoków `0x800011E0`: trójki 0,1,2,3,4), a `a1 = 0` dla `a0 ≥ 15` [V]; bazowe `a2 = word[0x8008A9A0 + 4·a1]` = **550, 660, 750, 1000, 330** [V ROM]. Skalowanie `word[0x8008A9B4 + 4·a1]/100.0` (wszystkie 5 = 50, czyli ×0,5; stała double 100.0 z `0x80001220`) [V].
  - Tryb `byte 0x800C5B30` (1/2/3/4 = liczba graczy [I]): `a2 ×= 0,5` dla statków, które NIE są graczem (porównanie z `0x800A5E2C`, `0x800A9F8C`, `0x800A9F90`, `0x800A9F94` zależnie od trybu) – czyli AI dostaje połowę wartości w grze 1–4 graczy [V odczyt].
  - Dla `0x800C5B30 ≥ 2` i statku będącego graczem: `a2 += a2 · 0,25` (double 0,25 z `0x80001228`) → ×1,25 dla graczy w multiplayerze [V].
  - Flaga `byte 0x800923F9` (na starcie 0 w ROM) zmienia tylko wybór indeksu (`0x800A9F94`) – tryb specjalny/demo [?].
- Nie wiem, jaki dokładnie argument dostaje `func_80020CF8` w miejscu wywołania 0x80022084 (adres `0x8009BCE0` jest wyliczany obok, ale tylko w opóźnionym slocie – [?]); w doc 58 wcześniej zapisano go jako argument – **to nieudowodnione**.

---

## Dodatek: `func_80020F30` 0x80022300–0x80022640 – napęd AI wzdłuż toru i pola przyspieszające [V odczyt; interpretacja [I]; sprzeczności [?]]

- **Wektor prędkości docelowej (0x80022300–0x800223AC):** każda składowa kierunku `sp+0x40/44/48` jest mnożona przez `(u16)ship+0x98` i dzielona przez długość (wynik `func_8001CEC4`) → wektor o długości = prędkość [V]. (Kod dzielenia ma standardowe zabezpieczenia dzielenia przez 0 i −1/INT_MIN – pominięte [V].)
- **Odcinek ścieżki (0x800223B4–0x80022430):** punkty `A = pozycja(s0) + sp+0x30..38`, `B = pozycja(s2) + sp+0x30..38` (zapis do `sp+0x80..88` i `sp+0x90..98`). Wektor `sp+0x30..38` pochodzi z wcześniejszych części funkcji (przesunięcie boczne / „tor jazdy" AI [?]).
- **`func_8001EE08(out=sp+0x60, pozycja statku +0x44/48/4C, +0x50, odcinek A–B)`** → najbliższy punkt na odcinku [I; nazwa z poprzednich dokumentów].
- **Przyspieszenie:** `ship+0x64 = sp+0x40 + (najbliższy.x − ship.x)`; `+0x68`, `+0x6C` analogicznie [V]. Następnie `ship+0x54/58/5C += ship+0x64/68/6C` (prędkość += przyspieszenie) [V]. Czyli AI nie ma „sterowania" jak gracz – prędkość jest ciągnięta ku punktowi ścieżki i kierunkowi toru [I].
- **`func_800231E8(ships, idx, sp+0xB0, sp+0xB2)`** zwraca dwa `s16` (znaczenie [?], użyte niżej do znaku `sp+0xB0`).
- **Pola przyspieszające (0x800224E0–0x800225E8) [I]:** jeśli ściana/face bieżącego rekordu (`s6`) ma flagę `+0xF & 0x20` i `sp+0xB0 < 0` (lub w drugiej gałęzi `> 0`) oraz ostatnio użyte pole (`ship+0xF8`) ≠ numer tej sekcji (`(s16)(sekcja+0x98)`) → `ship+0x98 += 0x113 (275)` gdy (`word 0x800A10C0 == 0` i `word 0x800C5B2C == 7`), w pozostałych przypadkach `ship+0x98 += (u16)tablica[0x80091B58 + 4·klasa + 2]`; następnie `ship+0xF8 = (s16)(sekcja+0x98)`. Bez flagi → `ship+0xF8 = −1`. Funkcja flagi 0x20 = „pole przyspieszające" jest wnioskiem [I] (do sprawdzenia w grze [N]).
- **Boost (0x800225EC…):** `if (s16)ships[idx]+0xA0 > 0` (licznik boostu **tego samego statku**; wcześniejszy zapis (zapis o statku gracza) był nieścisły) → ta sama premia (0x113 albo tablica 0x80091B58), po czym `ships[idx]+0xA0 −= 1` [V; dalszy ciąg w następnym dodatku].
- Do odczytu z ROM: tablica `0x80091B58` (wpisy 4-bajtowe, `u16` z `+2`).

---

## Dodatek: `func_80020F30` 0x80022640–0x80022930 – boost, siła unoszenia i kąty AI [V odczyt; interpretacja [I]]

- ROM [V]: `u16 0x80091B58 + 4·klasa + 2` = **80, 140, 200, 210** (klasy 0–3) – premia prędkości za pole przyspieszające/boost AI (`ship+0x98 += wartość`, w wyjątkowym trybie `0x800A10C0 == 0 && 0x800C5B2C == 7` stałe 0x113 = 275). Po dodaniu: `ship+0xA0 −= 1` (jak u gracza: licznik boostu) [V].
- **Siła unoszenia AI (0x8002267C–0x800227E8):** `func_8001812C(sekcja, s6, 0, sp+0x50)` (wierzchołek 0 face'a), `func_80026C00` (odległość punktu od płaszczyzny face'a, doc wyżej) → `h`; `h = max(h, 0x32)` (50). Dla każdej osi: `ship+0x64/68/6C = (((normalna_i << 14) / h) − (normalna_i << 6)) >> 8` (normalne z face'a `+8/+0xA/+0xC`), następnie `ship+0x54/58/5C += ship+0x64/68/6C` [V]. To nadpisuje przyspieszenie z poprzedniego bloku (0x80022300), czyli **siła unoszenia/odpychania od toru jest liczona po napędzie** i wpływa na tę samą prędkość [V]; „sprężyna" `n·(2¹⁴/h − 2⁶)>>8` ma punkt zerowy przy `h = 256` [I, arytmetyka: 2¹⁴/256 = 64].
- **Kąty (0x800227EC–0x80022908):** `s0 = sqrt(sp40² + sp48²)` (`func_80019F90`), yaw: `ship+0x7A = −atan2(sp40, sp48) − ship+0x74 + ship+0x80`, `ship+0x80 −= ship+0x80>>3` (wygładzanie), normalizacja do ±0x800 (±0x1000 przy przejściu), `ship+0x74 += ship+0x7A >> 4`; pitch: `ship+0x7C = −atan2(sp44, s0) − ship+0x76`, `ship+0x76 += ship+0x7C >> 4`; przechył: `func_8001CF50(ship+0x7A, 2)` wynik `r`; `ship+0x7E = ship+0x7E + r − (…>>1)`, `ship+0x78 += ship+0x7E − (…>>3)` (wygładzanie, szczegóły drugiego rzędu [?]) [V odczyt]. Czyli AI obraca się w kierunku wektora prędkości docelowej (jak gracz w doc wyżej, tylko bez wejścia z pada).
- Zakończenie: `func_8001812C(...)` ponownie, `if (s16)ship+0xC6 > 0` → skok do 0x80022C74 [V] (opis od 0x80022930 – wcześniejsze akapity doc 58).
- **Status `func_80020F30`:** przeczytana w całości w ciągu kilku przebiegów; **otwarte [?]:** kierunki ukrytych skoków warunkowych (filtr), znaczenie `sp+0x30..38`, `func_800231E8`, `func_8001CF50`, `func_80022F38/FD0`, brak testów w grze [N].

---

## Dodatek: `func_8001CF50` i `func_800231E8` [V odczyt; interpretacja [I]]

- **`func_8001CF50(a0, a1)`** = `sign(a0) · (|a0| >> a1)` (przesunięcie z zaokrągleniem do zera, symetryczne dla ujemnych) [V]. W `func_80020F30` użyte jako `r = func_8001CF50(ship+0x7A, 2)` przy wygładzaniu przechyłu (czyli `r = ±(|yaw_rate|>>2)`).
- **`func_800231E8(ships, idx, out1 (s16*), out2 (s16*))`** [V]: pierwszy face toru (`+0xF & 1`) sekcji statku; wierzchołki 0 i 1 tego face'a (`func_8001812C`): `E = V0 − V1`. `D1 = pozycja_sekcji(+0xC/10/14) − pozycja_statku(+0x44/48/4C)`, `D2 = pozycja_sekcji − V1`.
  - `*out1 = −(D1·E) >> 16`, `*out2 = (D2·E) >> 16` (rzuty na krawędź face'a).
  - `ship+0x10`: bit `0x20` ustawiony gdy `*out1 > 0`, wyczyszczony w przeciwnym razie; `ship+0xAC = (u16)*out1`.
  - [I] `*out1` ≈ poprzeczne przesunięcie statku względem środka sekcji wzdłuż krawędzi face'a (prawdopodobnie poprzecznej do toru), bit 0x20 w `ship+0x10` = strona toru; `ship+0xAC` = ta wartość (zapamiętana). **To zmienia wcześniejszą interpretację pola przyspieszającego w `func_80020F30` (0x800224E0):** warunek `sp+0xB0 <0 / >0` jest znakiem tego przesunięcia, więc pole 0x20 face'a może dotyczyć strony toru, a nie klasycznego „speed padu" → **interpretację „pole przyspieszające" obniżam do [?]**, wymaga potwierdzenia (np. przez prześledzenie flag face'ów w danych toru [N]).

---

## Dodatek: `func_80022F38`, `func_80022FD0` – linia jazdy AI i omijanie [V odczyt; interpretacja [I]]

- **`func_80022F38(out, ships, rec_face, idx)`** [V]: wierzchołek 0 face'a `rec_face` sekcji statku `idx` → `V`; punkt ścieżki `P = *(0x800A9F9C) + ((s16)ship+0xCC << 4)` (rekord 16 B: `+0` u16 postęp toru – patrz doc 58 wyżej, `+4/+8/+0xC` trzy `s32` – współrzędne [I]); `out[0..2] = P(+4,+8,+0xC) − V`. **To jest wektor `sp+0x30..38` z `func_80020F30`** – przesunięcie „linii jazdy" AI względem wierzchołka face'a, dodawane do punktów odcinka A/B (akapit wyżej) [V]; rozwiązuje wcześniejsze [?] o `sp+0x30`.
- **`func_80022FD0(out, ships, idx_własny, idx_z_przodu)`** [V odczyt]: dla obu statków `func_800231E8` (poprzeczne przesunięcia `a1,a2` / `b1,b2`), wartości ograniczane do przedziału, następnie: jeśli `|a1 − b1| < 20` (statki blisko siebie na szerokości toru) ustawia flagi `s1 |= 1` gdy `|−a2 − a1|` ≥ 21 oraz `s1 |= 2` gdy `|b2 − b1|` ≥ 21; zależnie od porównania `a1 < b1` i flag wywołuje `func_80023430(out, ships, face, idx)` (jeden kierunek) lub `func_800234DC(...)` (drugi kierunek), a przy większej odległości poprzecznej zwykłe `func_80022F38`. Wniosek [I]: **AI omija statek z przodu, przesuwając linię jazdy na bok z większą ilością miejsca** – wywoływane z `func_80020F30` (0x80021668), gdy statek z przodu jest bliżej niż 0x20 (patrz akapit „odległość AI od gracza"). `func_80023430` / `func_800234DC` nieprzeczytane [?].

---

## Dodatek: `func_80023430`, `func_800234DC` – przesunięcie linii jazdy do krawędzi [V odczyt]

- **`func_80023430(out, ships, rec_face, idx)`**: `out = (V0 − V1) >> 1` (po składowych, `V0`, `V1` = wierzchołki 0 i 1 face'a z `func_8001812C`) [V].
- **`func_800234DC`**: to samo z zamienionymi wierzchołkami: `out = (V1 − V0) >> 1` [V].
- Czyli w `func_80022FD0` omijanie = przesunięcie linii jazdy o **połowę wektora krawędzi face'a w jedną albo drugą stronę** (zamiast linii środkowej z `func_80022F38`) [V]. Jeśli ta krawędź jest poprzeczna do toru (jak wynika z `func_800231E8`, patrz wyżej), jest to przesunięcie ku lewej/prawej krawędzi toru [I].
- Po tych krokach `func_80020F30` i jej funkcje pomocnicze są opisane w doc 58; **otwarte [?]:** kierunki części skoków warunkowych, wpływ `sp+0xCE`, dokładny wybór wariantów w `func_80012760`.

---

## Dodatek: `word 0x80091C10` – kto go używa [V grep po wygenerowanym kodzie]

- Bezpośrednie odwołania (`lui 0x8009` + `0x1C10`) istnieją tylko w dwóch funkcjach: `func_800248D8` (odpowiedź powierzchni gracza, wołana z `func_8001DB1C`) i `func_80024B2C` (wariant AI, wołany z `func_80020F30`). Obie robią na wejściu `if (h < *(0x80091C10)) *(0x80091C10) = h` (`h` = argument `a2` – odległość od face'a) [V].
- Wartość początkowa w ROM = **0** [V]. Nigdzie w kodzie nie znalazłem zerowania ani odczytu poza tymi dwiema funkcjami [V grep; czyszczenie hurtowe typu memset całego bloku danych nie jest wykluczone [?]].
- Wniosek [I]: to „najniższa dotychczas zmierzona wysokość nad torem" (min `h` w bieżącym przebiegu), być może pozostałość debugowa lub używana przez kod, którego nie znalazłem; **nie ma wpływu na rozgrywkę, o ile nikt jej nie czyta** [I]. Port nie musi jej obsługiwać.

---

## Dodatek: losowanie przedmiotu – `func_80043A08`, `func_80040984`; `func_80049720/38` [V odczyt; interpretacja [I]]

- **`func_80043A08(ships, idx)`** [V]: jeśli `byte 0x800C5B78 != 0` i `ship+0xBE == 0` (brak oczekującego przedmiotu): losuje `r = func_8001CFAC() & 7` i wybiera przedmiot z tablicy skoków `0x80001F00`: r=0 → **2**, r=1 → **1**, r=2 → **5**, r=3 → **3**, r=4 → **0xE**, r=5 → **0xC**, r=6 → `func_80040984(idx)` (przedmiot specjalny), r=7 → **2** (domyślnie). Jeśli wylosowany == `ship+0xBF` (poprzednio przyznany) – losuje ponownie; w przeciwnym razie `ship+0xBE = ship+0xBF = przedmiot`. [V]
- **Rozkład** (przy pominięciu powtórek): 2 – 2/8, po 1/8: 1, 5, 3, 0xE, 0xC oraz „specjalny" [V arytmetyka z tablicy].
- **`func_80040984(idx)`** [V]: grupa `g = idx/3` (mnożenie przez 0x55555556; 5 grup) → przedmiot specjalny: g=0 → 0x10, g=1 → 0xF, g=2 → 0x11, g=3 → 0x13, g=4 → 0x12 (tablica `0x80001BB8`; kolejność przypisania wartości do przypadków wynika z czytania kodu – [V odczyt, nie sprawdzono w grze N]). Tryb `byte 0x800923F9` podmienia `idx` na statek z `0x800A9F94/0x800A9F90` [?].
- **Wniosek [I]:** `ship+0xBE` to **numer przedmiotu/broni w „slocie"**, `ship+0xBF` – poprzedni numer (anty-powtórka). To potwierdza opis użycia przez AI w akapicie „użycie przedmiotu" i wyjaśnia wartości 0x10/0x11 w `func_80027514` (przedmioty specjalne grup 0 i 2 – zeruje `0x80091E78/7C` [?]). Kto wywołuje `func_80043A08` (podniesienie pola z bronią?) – [?], nieprzeczytane.
- **`func_80049720(a0, p)`**: `word[0x8009203C + 4p] = a0`. **`func_80049738(a0, p)`**: `word[0x8009204C + 4p] = max(stara, a0)` [V]. Tablice 4-elementowe (po jednym wpisie na gracza); odczyty w `0x80049770`, `0x800498B8/CC`, `0x8006CA70`, `0x8006CDF4` [V grep] – ich treść nieprzeczytana; hipoteza [I]: siła/czas wibracji pada (Rumble Pak) – wywołana z `func_800248D8` z wartością 3.

---

## Dodatek: tablice `0x8009203C` (drżenie kamery) i `0x8009204C` (wibracje) [V odczyt; nazwy funkcji niskiego poziomu [I]]

Poprawka wcześniejszej hipotezy: dwie tablice 4-elementowe (po jednym `word` na gracza) to **dwa różne mechanizmy**:

- **`0x8009203C + 4p` = licznik drżenia kamery/ekranu gracza `p`** [V]. Ustawia go `func_80049720(wartość, p)`. `func_80049760(p)` (wołana co klatkę [I]): jeśli licznik `N > 0`, do dwóch pól obiektu pod wskaźnikiem `*(0x800CBAF0 + 28·p)` (`+0x14` i `+0x1C`) dodaje `rand % N + N/2` (po jednym losowaniu `func_8001CFAC` na pole), po czym `N −= 1` [V]. Czyli wartość = czas trwania i siła drżenia zarazem; wygasa liniowo [I].
- **`0x8009204C + 4p` = czas wibracji pada (Rumble Pak) gracza `p`** [V]. Ustawia go `func_80049738(wartość, p)` jako `max(stara, wartość)` (np. `3` w `func_800248D8` przy zderzeniu `h ≤ 0`). `func_8004986C(p, flaga)` [V]: port kontrolera = bajt `0x800C5B20 + 4p + 0x3B`; z `flaga ≠ 0` natychmiast zeruje stan (`0x8009205C[port] = 0`, `func_80049B0C`, `0x8009204C[p] = 0`); w przeciwnym razie, gdy licznik `≥ 2`: jeśli silnik wyłączony (`0x8009205C[port] == 0`) wywołuje `func_80049AA8` (start wibracji [I]) i ustawia stan 1, następnie `licznik −= 1`; gdy `< 2` → `0x8009205C[port] = 0`, `func_80049B0C` (stop [I]). Na PC odpowiada to `SDL_GameControllerRumble` – **nie zaimplementowane w porcie**, o ile nie sprawdzono inaczej [?].

---

## Dodatek: `func_80024BF4` – powtarzalność reszty ciała (0x80025360–0x80025600 czytane) [V odczyt; reszta [?]]

W przeczytanym fragmencie (drugi punkt sondy `sp+0x38..40`, rekord sąsiedniej ściany `fp += 0x14`) powtarza się **ten sam schemat**: punkt sondy → `func_80026C00` (odległość od płaszczyzny ściany) → przy `h ≤ 0`: jeśli sekcja ma `+0x94 & 0x18` → `func_80026CD0` (punkt w czworokącie) i dopiero przy trafieniu `func_80026060(ship, ściana, −s5)` + `s4 = 1`; jeśli nie ma tych bitów → `func_800263EC(...)` (łagodniejsza reakcja) lub `func_80026060`. Pozostałe ~600 linii (0x80025600–koniec) to według liczby wywołań (doc wyżej: `func_80026CD0` ×27) kolejne warianty tego schematu dla sąsiednich sekcji/ścian – **nie przeczytane linia po linii [?]**, więc nie twierdzę, że są identyczne.

---

## Dodatek: `ship+0xAE` = przemieszczenie statku w ostatniej klatce (rzeczywista prędkość); `func_8001F710` = pętla aktualizacji statków [V odczyt]

**KOREKTA (po dokładniejszym odczycie, ten dodatek zastępuje wcześniejszą interpretację „odległość od punktu odniesienia”):** punkt `sp+0x18..20` to **pozycja tego samego statku zapisana tuż PRZED wywołaniem jego callbacku** (`0x8001F804–0x8001F814`: `sp+0x18/1C/20 = ship+0x44/48/4C`). Po callbacku `ship+0xAE = |nowa pozycja − stara pozycja|` [V].

- **Jedyny zapis `ship+0xAE`** w całym kodzie: `0x8001FB04` w `func_8001F710`: wektor `ship.pos(+0x44/48/4C) − sp+0x18..20` → `func_8001CEC4` (długość) → `sh v0, 0xAE(ship)` [V]. Czyli `ship+0xAE` = **długość przesunięcia statku w tej klatce** (nowa pozycja minus pozycja sprzed callbacku) [V]; jednostki pozycji/klatkę, czyli faktyczna prędkość po kolizjach. Odczyty: `func_80020F30` (0x80021650, 0x800217A8, 0x80021924, 0x80021AC8) i `func_80023768` (0x80023778) [V grep].
- **Skutek dla opisu AI:** warunek „`ship+0xAE < (s16)sp+0xBE`" w `func_80020F30` (akapit o przyspieszaniu AI) znaczy: **AI przesunęło się w ostatniej klatce o mniej niż statek gracza (jedzie wolniej niż gracz)** [V odczyt] – dopiero wtedy AI jest przyspieszane („gumowa nitka"); to nie jest ani licznik okrążeń, ani odległość od punktu. Poprawiam wcześniejszy zapis „licznik pozycji/okrążeń".
- **`func_8001F710`** (`RaceUpdate` wywołuje) [V]: w pętli po statkach wywołuje per-statkowy callback `ship+0x104` przez `jalr` (argumenty: baza statków, `s3`, indeks statku, `a3 = s6`, na stosie wskaźnik `0x10($sp)` = `(*(s4+0x38)·18 + s5)`), a po nim `func_800237B0(idx, ships, s3)`; kończy `func_8001F078` (`RaceSetupShips`). To jest **miejsce wywołania** `func_80020F30` / `func_8002033C` / `func_80027B20` (doc wyżej: setery callbacku) [V odczyt, nazwa [I]].

- **Szczegóły `func_8001F710`** [V odczyt]: pętla po 15 statkach liczy te bez bitu `ship+0xB0 & 0x8000`; przy zerowej liczbie lub niezerowym słowie flagi na `0x8001F79C` wychodzi; `func_8001FB60` (kolejność/ranking, [?]); pętla po `(s16)0x8009BC70` statkach w kolejności z tablicy `*(0x800AA02C)` (+2 + 4·i, `s16` = indeks statku); zależnie od `g_gameType (0x800AA024)` = 1/3/6/inne wybiera wskaźnik rekordu wejścia pada (`0x800A9FA0 + 18·numer_wejścia`, numer z `0x800C5B20 + 0x38..0x44`) i wywołuje `ship+0x104` z tym wskaźnikiem na stosie (AI dostaje też jakiś wskaźnik – ignorowany [I]); po callbacku `func_800237B0(idx, ships, s3)` [V].

---

## Dodatek: kolizje statek–statek: `func_800237B0`, `func_80023838` (początek) [V odczyt; interpretacja [I]]

- **`func_800237B0(idx, ships, p)`** (wołana z `func_8001F710` po callbacku statku) [V]: jeśli `ship+0xB0 & 0x100 == 0`: `inny = func_80023588(ships, idx)` (statek bezpośrednio przed w rankingu); gdy `≠ −1` → `func_80023838(ships, p, inny, idx)`.
- **`func_80023838(ships, p, A, B)`** (493 instr.; A = statek z przodu, B = bieżący) – początek 0x80023838–0x80023A8C [V]:
  - wektor różnicy pozycji `(A.pos − B.pos) >> 3` (po osiach), długość `func_8001CEC4`; **gdy długość ≥ 0x78 (120) → wyjście** (brak kontaktu) [V].
  - `func_80023FEC(B, A, p, ships)` – test kolizji; dalej tylko gdy zwraca 1 [V; treść funkcji nie czytana [?]].
  - **Masy:** `mB` = `(s16)ship_B+0x82` jeśli B jest statkiem gracza (porównanie z `0x800A5E2C`, `0x800A9F8C/90/94`), w przeciwnym razie `(ship_B+0x82) << 1`; analogicznie `mA`. **Statki AI liczą się więc jako dwa razy cięższe w kolizji** [V odczyt; `+0x82` = masa/„waga" [I]].
  - **Prędkość środka masy** po osiach: `v = (vB·mB + vA·mA) / (mB + mA)` (`ship+0x54/58/5C`) → `sp+0x38/3C/40` [V]. Dalszy ciąg (reakcja, efekty `func_80042764`, `func_80049738`, `func_800664EC`, dźwięk) 0x80023A8C–0x80023FA8 – nie przeczytany w tym przebiegu [?].

---

## Dodatek: `func_80023838` – reakcja na zderzenie statków (0x80023A8C–0x80023CF8) [V odczyt; nazwy fizyczne [I]]

Oznaczenia: `Vc` = prędkość środka masy (akapit wyżej, `sp+0x38/3C/40`), `vB`, `vA` = prędkości (`ship+0x54/58/5C`), `A` = statek z przodu, `B` = bieżący.
1. **Cofnięcie ruchu z tej klatki:** `pos −= func_8001CF50(v, 6)` (czyli `|v|>>6` ze znakiem) dla obu statków – odwraca przesunięcie wykonane w kroku fizyki [V].
2. **Odbicie ze współczynnikiem 0,5:** `vB' = Vc + ((Vc − vB) >> 1)`, `vA' = Vc + ((Vc − vA) >> 1)` po osiach (zapisy `sp+0x58..60` i `sp+0x68..70`, potem `ship+0x54/58/5C`) [V]. To odbicie częściowo sprężyste (e = 0,5), zachowujące pęd z uwzględnieniem mas (AI liczone podwójnie, akapit wyżej) [I].
3. **Rozsunięcie statków:** `d = A.pos − B.pos` (`sp+0x48..50`); `vA += d << 2`, `vB −= d << 2` (po osiach) [V] – impuls odpychający proporcjonalny do przenikania.
4. Następnie (od 0x80023CC0) przesunięcie pozycji o `func_8001CF50(v, 6)` z nowymi prędkościami (ponowne zastosowanie ruchu) – dla B widoczne, dla A analogicznie [V początek]. Dalszy ciąg 0x80023CF8–0x80023FA8 (efekty, dźwięk, wibracje, `func_80042764`, `func_80049738`, `func_800664EC`) nie przeczytany [?].

---

## Dodatek: `func_80023838` – efekty zderzenia (0x80023CF8–0x80023FC4) [V odczyt; znaczenia efektów [I]]

- Po ponownym przesunięciu pozycji (`pos += func_8001CF50(v, 6)`, obaj) sprawdzane jest `ship+0x10 & 0x80` u obu statków; **jeśli którykolwiek ma ustawiony bit 0x80 – efekty pomijane** (bit „kolizja już obsłużona" [I]; gdzie jest zerowany – nieznane [?]) [V].
- Efekty (tylko gdy żaden nie ma bitu): punkt środkowy `M = (A.pos + B.pos) >> 1` → `func_80042764(0x82, A, 0, …)` oraz `func_80042764(0x82, B, 0, …)` (efekt/obiekt typu `0x82` przy każdym statku [I]; funkcja zapisuje `word 0x800AAEC0`, doc 04) [V].
- **Gracze:** dla każdego z czterech statków graczy (`0x800A5E2C`, `0x800A9F8C`, `0x800A9F90`, `0x800A9F94`; sprawdzane zależnie od `byte 0x800C5B30` ≥ 2/3/4) jeżeli A lub B jest tym graczem: `func_80049738(3, numer gracza 0..3)` (wibracja pada, doc wyżej) + `func_80014D38(3, 0xFF, 0xF, 0xF, 0x100)` (PlaySfx, dźwięk 3 [I; doc 04 `PlaySfx(id,obj)`]) [V].
- **Tryb 1 gracza (`byte 0x800C5B30 == 1`):** `func_800664EC(word 0x800AA0C4, 8, M, prędkość_A >> 6)` – ten sam efekt cząsteczek (iskry [I]) co w `func_8002682C` [V].
- Na końcu `ship+0x10 |= 0x80` dla obu statków [V]. `func_80023FEC` (test kolizji wołany na początku) – nie przeczytana [?].

---

## Dodatek: bit `ship+0x10 & 0x80` i `func_80023FEC` (test kolizji statków) [V odczyt; interpretacja [I]]

- **Zerowanie bitu 0x80** [V]: w `func_80023838` ścieżka „odległość ≥ 0x78" (0x80023FA8–0x80023FC0) robi `ship+0x10 &= ~0x80` dla **obu** statków. Czyli bit 0x80 = „statki stykają się / kolizja już zgłoszona" i znika dopiero, gdy statki oddalą się na ≥ 120 (po `>>3`); do tego czasu efekty (dźwięk, wibracja, iskry) nie powtarzają się [V odczyt, interpretacja [I]]. Gdy odległość < 120, a `func_80023FEC` nie zwróci 1, stan bitu się nie zmienia (skok do 0x80023FC4) [V].
- **`func_80023FEC(B, A, p, ships)`** (543 instr., stos 0x208) [V struktura; szczegóły [?]]: dla każdego z dwóch statków buduje macierz świata: `func_80019808(macierz *(s4+0x30), pozycja +0x44/48/4C, …)` oraz `func_800199B0(macierz, kąty +0x74/+0x76/+0x78)` (przesunięcie + obrót, jak przy rysowaniu statku [I]); potem 4 × `func_8001ECBC(out, lista wierzchołków modelu z tablicy `p + 4·(s16 ship+0)`, `*(p+0x78)`, numer 0..3)` – cztery punkty narożne/obrysu modelu każdego statku w układzie świata [I], i serie `func_8001CE80(…)` (17 instrukcji; test/obliczenie względem płaszczyzny [?]). Wynik 1 = kolizja brył obu statków [I]. **Statki zderzają się więc według obrysu modelu (obrotu zależnego od kątów), nie samej kuli** – a jednak wstępny test odległości `< 120` ogranicza sprawdzanie [V]. Pełny opis algorytmu nie wykonany [?].

---

## Dodatek: `func_8001FB60(ships)` – ranking statków (kolejność na torze) [V odczyt; tie-break [I]]

- Tablica rankingu: `*(0x800AA02C)` – wpisy po 4 B: `u16 +0` = **postęp na torze** statku (`*(u16)(*(0x800A9F9C) + ((s16)ship+0xCC << 4))`), `u16 +2` = **indeks statku**; liczba wpisów `s16 0x8009BC70` [V].
- Krok 1 (0x8001FB9C–0x8001FC44): przepisuje do tablicy tylko statki bez `ship+0xB0 & 0x8000` (statki z tą flagą są pomijane – prawdopodobnie ukończone/wyłączone [I]), zapisuje ich postęp i indeks, ustawia `0x8009BC70 = liczba`. Gdy liczba < 2 – koniec [V].
- Krok 2 (0x8001FC54–0x8001FEC4): **sortowanie bąbelkowe** po `s16` postępu: jeśli `wpis[i].postęp < wpis[i+1].postęp` → zamiana miejscami (cały wpis 4 B); powtarza do braku zamian (`s5` jako flaga) [V]. Czyli **większy postęp = wyższe miejsce** (kolejność malejąca) [V].
- Przy **równym postępie** (`==`): porównuje (`func_8001CC94` = kąt między wektorami, `func_80014C80` = cos, `func_8001CEC4` = długość) projekcję położenia statku względem punktu sekcji toru i kierunku następnej sekcji: wektor `ship.pos − sekcja.pos` i `następna.pos − sekcja.pos` (`sp+0x20..48`) – daje „postęp wewnątrz sekcji" (iloczyn długość×cos`>>12`) i zamienia, gdy niższy [V odczyt, sens [I]].
- To jest źródło kolejności używanej przez `func_80023588`/`func_80023674` (statek przed/za bieżącym w rankingu; doc wyżej) i pętli w `func_8001F710` [V].

---

## Dodatek: parametry statków z ROM (`func_80012760`, tabele `0x8008AB48…`) [V odczyt ROM; nazwy pól [I]; opis układu: doc 13]

Doc 13 (§ „Statystyki statków") opisuje, że `func_80012760` czyta tabele po indeksie zespołu `a2 = idx/3` (0 Auricom, 1 Feisar, 2 Qirex, 3 Piranha, 4 AG Systems – kolejność wg doc 13/tablicy modeli) i klasie prędkości (4 bloki); poniżej **wartości z ROM** (`u16`, po 5 na blok; Auricom, Feisar, Qirex, Piranha, AG):
- **`ship+0x82`** (tablice `0x8008AB48`, `AB90`, `ABD8`, `AC20`; adresy wg `lui 0x8009 + (−0x54B8/−0x5470/−0x5428/−0x53E0)`): we wszystkich czterech klasach prędkości jednakowo **160, 130, 165, 130, 150** [V]. Pole użyte w kolizji statków jako „masa" (AI ×2, akapit wyżej) [I] – Qirex najcięższy, Feisar i Piranha najlżejsze.
- **`ship+0x9E`** (maksimum przepustnicy; `0x8008AB54`, `AB9C`, `ABE4`, `AC2C`): klasa 0: **880, 690, 930, 860, 810**; klasa 1: 1160, 860, 1260, 1180, 1030; klasa 2: 1480, 1130, 1580, 1550, 1350; klasa 3: 1890, 1470, 2000, 1900, 1750 [V]. Rosną z klasą, w każdej Qirex najwyższe, Feisar najniższe.
- **`ship+0xAA`** (stała oporu `T=…` w `func_8001DB1C`; `0x8008AB84`, `ABCC`, `AC14`, `AC5C`): klasy 0–1: **12, 8, 14, 5, 10**; klasa 2: 10, 6, 10, 4, 8; klasa 3: 8, 6, 8, 4, 6 [V].
- Weryfikacja zbieżności z doc 13 [V]: broń drużynowa z `func_80040984` dla grupy 3 (Piranha) = **0x13** (Stealth) – zgodne z opisem w doc 13 (Phantom Pain).

---

## Dodatek: parametry statków z ROM – ciąg dalszy (`+0xA4`, `+0xA6`, `+0xA8`) [V odczyt ROM; powiązanie z polami z `func_80012760` [V]]

Adresy tablic wynikają z `lui 0x8009 + offset` w `func_80012760` (stały krok bloku klasy = 0x48): `+0xA8` ← `0x8008AB60 + 0x48·klasa`, `+0xA4` ← `0x8008AB6C + …`, `+0xA6` ← `0x8008AB78 + …` (5 `u16` = Auricom, Feisar, Qirex, Piranha, AG):
- **`ship+0xA4`** (przyspieszenie skrętu [I]): jednakowo w 4 klasach: **155, 170, 150, 160, 160** [V].
- **`ship+0xA6`** (maksimum skrętu [I]): jednakowo: **2420, 2620, 2180, 2560, 2560** [V].
- **`ship+0xA8`** (stała oporu, jak w wzorze `T=((s16)0xA8·(0x4A−…))>>7`): klasy 0–1: **140, 130, 145, 130, 135**; klasy 2–3: **150, 140, 155, 130, 145** [V].
- Wniosek [I]: Feisar najlepiej skręca (170/2620) i ma najmniejszy opór, Qirex najgorzej skręca (150/2180), ale ma największą masę i prędkość maksymalną; AG i Piranha pośrednio (uwaga: kolejność zespołów wg indeksu `idx/3` z doc 13; **nie weryfikowane w grze [N]**).

---

## Dodatek: tabele AI `ship+0xBC` / `ship+0xBA` z `func_80012760` (0x800135A4–0x800136D4) [V odczyt ROM i kodu; znaczenie [I]]

- Wybór tablicy: bajt `lb 0x8(t8)` porównywany ze stałymi 0/1/2/3 (`s6=1`, `fp=2`, `s7=3`) – 4 poziomy (prawdopodobnie klasa prędkości, jak `0x800A10C0` [?], nie sprawdzone skąd dokładnie `t8`). Dla poziomu `L` i indeksu statku `i` (0–14): `ship+0xBC = u16 tab_BC[L][i]` (offset +2 w 4-bajtowym wpisie), `ship+0xBA = u16 tab_BA[L][i]`. Tabele po 15 wpisów, ROM `0x8008AC68`(BC L0), `0x8008ACA4`(BA L0), `0x8008ACE0`/`0x8008AD1C` (L1), `0x8008AD58`/`0x8008AD94` (L2), `0x8008ADD0`/`0x8008AE0C` (L3) [V].
- **`+0xBC` (docelowa prędkość AI, jednostki `ship+0x98`)**, kolejno statki 0–14:
  - L0: 2180,2280,2380 | 2160,2260,2360 | 2140,2240,2340 | 2120,2220,2320 | 2100,2200,2300
  - L1: 2780,2880,2980 | 2760,2860,2960 | 2740,2840,2940 | 2720,2820,2920 | 2700,2800,2900
  - L2: 3380,3480,3580 | 3360,3460,3560 | 3340,3440,3540 | 3320,3420,3520 | 3300,3400,3500
  - L3: 3580,3680,3780 | 3560,3660,3760 | 3540,3640,3740 | 3520,3620,3720 | 3500,3600,3700
- **`+0xBA` (przyrost prędkości AI na klatkę)**: L0: 46,48,50|45,48,50|45,47,49|44,46,49|44,46,48; L1: 52,54,56|52,54,56|51,53,56|51,53,55|51,53,55; L2: 57,59,61|57,59,61|56,59,61|56,58,60|56,58,60; L3: 62,64,66|62,64,66|61,64,66|61,63,65|61,63,65 [V].
- Wzór: w obrębie zespołu (3 statki) różnica +100 w `+0xBC` między kolejnymi statkami; każdy kolejny zespół −20 [V obserwacja tabel]. Tabele te zasilają gałąź `ship+0xB2 ≤ 0` z `func_80020F30` (`ship+0x98 += ship+0xBA` gdy `ship+0xBC > ship+0x98`) – patrz wyżej [V].
- Po tym bloku następują korekty `+0xBC` zależne od klasy, toru i trybu – **patrz następny dodatek (poprawiony, zastępuje to uproszczone sformułowanie)** [V].

---

## Dodatek: korekty `+0xBC` w `func_80012760` (0x800136DC–0x800138E4) [V kod; znaczenie [I/?]]

- Rejestry [V]: `s5 = 0x800C5B20` = `frontendOptions_g` (0x80012E04: `lui 0x800C; addiu 0x5B20`); stałe `s6=1, fp=2, s7=3`. Pola: `s5+0x4` = klasa (0–3, doc 02), `s5+0xC` = `g_trackIndex` (doc 03), `s5+0x10` = liczba graczy, `s5+0x15` = bajt [?]. `t8` w wyborze tablicy (0x800135A8 `lb 0x8(t8)`) = trzeci argument funkcji (`a2`, zapisany `sw a2,0x100(sp)` @0x80012798) – **czym jest `a2` i jego bajt +0x8 nie ustalono [?]** (nie zakładać, że to klasa).
- Korekty `+0xBC` po wpisaniu tabel (czytane instrukcja po instrukcji, 0x800136DC–0x800138E4) [V]; `K` = `s5+0x4` (klasa), `T` = `s5+0xC` (`g_trackIndex`), `G` = g_gameType:
  - **Blok A** wykonywany, gdy `G==0` albo (`G==3` i liczba graczy `s5+0x10` ∈ {2,3}): `K==0` → brak korekty; `K==1` i `T==6` → `−200`; `K==2` i `T==6` → `−300`; `K==3` i `T∈{4,5,6,7}` → `−500` (każdy z czterech torów osobno sprawdzany).
  - **Blok C** (gdy `G` ≠ 0 i nie blok A): tylko `G==6` i bajt `s5+0x15==1`: `K==2` i `T==6` → `−300`; `K==3` i `T==5` → `−500`.
  - Pozostałe kombinacje: bez korekty [V].
- Sens: AI na wybranych torach (`g_trackIndex` 4–6) i wyższych klasach jest spowalniane (−200…−500 w jednostkach `ship+0x98`; to dotyczy tylko `K≥1`) względem tabel bazowych [I]. Znaczenie `s5+0x15` i bajtu `a2+8` nieustalone [?]; nie testowane w grze [N].

---

## Dodatek: argumenty `func_80012760` – rozstrzygnięcie `a2+8` [V kod RaceInit; zgodne z doc 02]

- Wywołania: `RaceInit (func_80029A70) @0x80029EF8` z `a0 = *(*(0x8008A98C)+0x20)`, `a1 = *(0x800AA0A4)` (tablica statków), **`a2 = 0x800A9F00`** (`lui 0x800B; addiu −0x6100`) oraz `func_8006C678 @0x8006C77C` z `a1/a2` z własnej struktury argumentów (`*(s4+0)`, `*(s4+4)`) [V].
- W RaceInit: `sb a3, 0x8(a2)` @0x80029B5C i `sh a1, 0x10C0(a0)` @0x80029B68 → **bajt `0x800A9F08` = klasa prędkości (0–3), ta sama wartość co `0x800A10C0`** [V]. Zatem wybór tablicy AI `+0xBC/+0xBA` (poprzedni dodatek) = **klasa prędkości (poziom 0–3)** [V]. Dla wywołania z `func_8006C678` wartość `a2` pochodzi z argumentu wywołującego – nie sprawdzono [?].
- W blokach korekt wcześniej użyte `s5+0x4` (frontendOptions+4) to to samo „klasa” (kopiowane do `0x800A9F08`) [V]; `s5+0x15` (bajt) nadal bez nazwy [?].

---

## Dodatek: bajt `frontendOptions_g+0x15` (`0x800C5B35`) [V zapisy; znaczenie [I/?]]

- Zapisywany w menu przez cztery bliźniacze funkcje (doc 04: napisy 'CURRENT AWARD'/'BRONZE'/'SILVER'/'GOLD'): `func_80055204` (`sb s5,0x15(s0)` @0x8005529C, s5=1), `func_8005544C` (@0x800554E8, =2), `func_80055694` (@0x80055730, =3), `func_800558E0` (@0x8005597C, =4) [V]. Każda ustawia też `+0x04` (klasa), `+0x08` (WAD toru z `func_80054E88`), `+0x0C` (indeks toru), `g_gameType` i `0x800AA020` [V z doc 04 i kodu].
- Wniosek [I]: `+0x15` = numer wariantu/trybu wyścigu wybranego w menu (1–4); w `func_80012760` korekta bloku C wymaga `g_gameType==6` i `+0x15==1` (zapis z `func_80055204`) [V]. Co dokładnie oznaczają wartości 1–4 (nazwy trybów w menu) – **nie ustalono [?]**. Zerowany przez `func_8006AFC8`, `func_8006BC84`, `func_80018AD4` (`sb zero,0x15(...)` – inne struktury lub ta sama, nie sprawdzono [?]).

---

## Dodatek: co ustawiają `func_80055204/8005544C/80055694/800558E0` [V kod, instrukcja po instrukcji]

- We wszystkich czterech identycznie [V]: `g_gameType (0x800AA024) = 6` (np. `addiu v0,0; 6` → `sw −0x5FDC` @0x800552D4, 0x8005551C, 0x80055768, 0x800559B4), `0x800AA020 = 2`, `frontendOptions+0x13 = 2`, `frontendOptions+0x10` (liczba graczy) `= 1`, `0x800923C8 = 0`, `+0x16 = bajt 0x80092390`, `+0x08` = WAD z `func_80054E88`.
- **Jedyna różnica**: `frontendOptions+0x15` = **1, 2, 3, 4** (odpowiednio funkcje 80055204, 8005544C, 80055694, 800558E0) [V]. To są więc cztery warianty wejścia w ten sam tryb (`g_gameType==6`, jeden gracz) – w menu z napisami 'CURRENT AWARD'/'BRONZE'/'SILVER'/'GOLD' (nagrody w mistrzostwach/„Challenge” [I]). `+0x15` = numer wariantu 1–4, najpewniej poziom/liga [I]; nazw w menu nie ustalono [?].
- Skutek dla AI: korekta `+0xBC` bloku C (patrz wyżej) obowiązuje w tym trybie tylko dla wariantu `+0x15==1` [V]; warianty 2–4 jej nie mają [V].
- Weryfikacja: w każdej z czterech funkcji `s5 = 1` (`addiu s5,zero,1` @0x8005523C (80055204), 0x80055484 (8005544C), 0x800556CC (80055694), 0x80055918 (800558E0)) i to `s5` trafia do `+0x10` – liczba graczy = 1 [V].

---

## Dodatek: warunek „statek za daleko od toru” w `func_8001DB1C` (0x8001E530–0x8001E628) [V odczyt; uzupełnia [?] z linii o progu 0x7D01]

- Wektor `d = (sp+0x70..78) − ship+0x44/48/4C`, gdzie `sp+0x70..78` = wynik `func_8001EE08(sp+0x70, ship+0x44/48/4C, ship+0x50, sekcja+0xC/0x10/0x14)` (najbliższy punkt względem środka sekcji; sens `func_8001EE08` [?]) [V wywołanie].
- Skalowanie [V]: jeśli `d.y > 0` → `d.y >>= 7` (x, z bez zmian); w przeciwnym razie `d.x,d.y,d.z <<= 3`. Potem `L = func_8001CEC4(d)`.
- **Gdy `L ≥ 0x7D01 (32001)`** (`slti … 0x7D01` + `bne` pomija blok, gdy mniej) [V]: `ship+0x104 = 0x80027B20` (func_80027B20), `ship+0xE4 = 500`, `ship+0x9C = 0` (przepustnica), `word 0x80091C30 = 0x3E8`, `ship+0x10 |= 0x401`, a przy `g_gameType == 1` także `halfword 0x800A1126 = 1` [V].
- Wniosek [I]: to przejście w stan odzyskiwania po wypadnięciu z toru – zgodne z wcześniejszym opisem `func_80027B20`; `0x80091C30` i `0x800A1126` – znaczenie [?]. Nie testowane w grze [N].

---

## Dodatek: `func_800283EC` = kamera „po wypadnięciu z toru” – czyta `word 0x80091C30` [V odczyt całej funkcji; rola [I]]

- Sygnatura [V]: `a0` = obiekt kamery (`s0`), `a1` = statek (`s1`), `a2` = `s6` (przekazywane dalej), `a3` = indeks gracza (`s2`); `s4` = jeden z czterech rekordów `0x800CBAF0 + 0x1C·p` (0x800D−0x4510, −0x44F4, −0x44D8, −0x44BC) zależnie od tego, czy `a3` = `0x800A5E2C`, `0x800A9F8C`, `0x800A9F90` czy `0x800A9F94`. Na końcu woła `func_800286D0(kamera, a2, a3, s4)` (nieczytana [?]).
- Gdy `word 0x800A9F70 == −1` (`lui 0x800B; lw −0x6090`; wg doc 52 = „menu/pauza nieaktywne”, więc kamera podąża za statkiem tylko poza pauzą [I]): zeruje `kamera+0x18..0x20` i `+0x28..0x30`, ustawia `kamera+0x08/0x0C/0x10 = ship+0x44 / (ship+0x48 − word 0x80091C30) / ship+0x4C`, `kamera+0x3E = 0`, `kamera+0x38 = ship+0x74` (yaw); jeśli `word 0x80091C30 ≥ 0x15F (351)` to `0x80091C30 −= 0x32 (50)` [V].
- **Zatem `0x80091C30` = wysokość kamery nad statkiem po utracie toru**: `func_8001DB1C` ustawia ją na `0x3E8 (1000)` (przy L ≥ 32001, poprzedni dodatek), a ta funkcja zmniejsza ją co wywołanie o 50 do 351 [V]. Kamera ma `y = ship.y − h`; kierunek osi y (czy to „nad”, czy „pod”) – nie sprawdzono [?].
- Gdy `ship+0x10 & 0x400` = 0 [V]: `kamera+0x48 = 0x8002824C`, `kamera+0x44 = 0x320`, `ship+0x10 &= ~2`; ustawia wskaźnik trybu kamery gracza (`0x800A1044`/`0x800A5E18`/`0x800A5E1C`/`0x800A5E20`) na **`0x8001AF88` (CamHandler_Fixed)** gdy `ship+0x10 & 4` (flaga kamery), w przeciwnym razie na **`0x8001ACAC` (CamHandler_A)** – dla wszystkich czterech graczy kod jest analogiczny [V]. Potem w pętli (maks. do `*(0x8008A98C+8)` kroków) przechodzi po łańcuchu sekcji `*(sekcja+4)` aż do sekcji z `+0x96 & 1` ustawionym i zapisuje ją w `kamera+0` [V].
- Nie testowano w grze [N]; funkcja nie ma bezpośrednich wywołań (wołana przez wskaźnik `kamera+0x48`/inny) [V doc 04].

---

## Dodatek: `func_800286D0` – fizyka kamery i macierz (0x800286D0–0x800288B4) [V odczyt; reszta [?]]

- Argumenty [V]: `a0` = obiekt kamery (`s0`), `a1` = obiekt modelu/renderu (`s2`; `*(s2+0xB4)+0x30` = macierz) – **nie** struktura statku `ship[]` (tam `+0xB4` to klucz postępu), jest to argument `a2` z `func_800283EC`, którego pochodzenie [?], `a2` = indeks gracza (`s1`), `a3` = rekord `0x800CBAF0+0x1C·p` (`s5`). Na wejściu `func_8004F660(0x800C44C0)` [?].
- Gdy `word 0x800A9F70 == −1` (brak pauzy, doc 52) [V]: prędkość kamery `v = kamera+0x18/0x1C/0x20` `+=` przyspieszenie `kamera+0x28/0x2C/0x30`; następnie tłumienie `v −= v>>3` (po osi, ~12,5 % na krok); pozycja `kamera+0x08/0x0C/0x10 += v>>6`; `yaw = func_8001CF6C((u16)kamera+0x38 + (u16)kamera+0x3E)` zapisany w `+0x38` [V].
- Następnie [V]: `func_80019808(macierz, pozycja>>1, ...)` (translacja = połowa pozycji), `func_800199B0(macierz, yaw(+0x38), +0x3A, +0x3C)` (obrót), `macierz+0x40 = 1`, `macierz+0x44 = *(a3+0)`. Liczona jest odległość `L` (`func_8001CEC4`) między pozycją statku gracza `p` (`*(0x800AA0A4)+p·0x108+0x44..0x4C`) a kamerą; gdy `L < 0x3A98 (15000)` wołane jest `func_80019CE0(macierz)` i dalej kod rysowania (nieczytany) [V początek; dalszy ciąg [?]].
- Tłumienie 1/8 na krok przy kroku fizyki (30 Hz w logice) – wpływ na płynność kamery w 60 FPS nie analizowany [?]. Nie testowano w grze [N].

---

## Dodatek: `func_800286D0` – koniec (0x800288B4–0x8002893C) [V odczyt całości; funkcje wołane nieczytane [?]]

- Gałąź `L < 15000` (odległość kamera–statek gracza) [V]: `v = func_80019CE0(macierz obiektu)`; `slot = *(0x800A0EE0 /*g_dlWrite*/) + (word 0x800A0F34)·64`; `func_80019E2C(v, slot)` (zapis macierzy w formacie N64, 64 B, jak w doc 03: 0x800A0EE0 = bufor DL, 0x800A0F34 = licznik macierzy) ; `word 0x800B−0x5200 (=0x800AAE00) += (s16)(obiekt+0x20)`; `func_8004FA30(0x800C44C0, *(obiekt+0x2C), slot)` – dołączenie obiektu do listy rysowania z macierzą; licznik `0x800A0F34 += 1` [V].
- Zawsze na końcu: `func_8004F790(0x800C44C0, s3)`, gdzie `s3` = argument stosowy (5.) przekazany z wywołującego [V]; nazwa/rola `func_8004F660/F790/FA30` [?] (wzorzec: begin/end bufora rysowania).
- Wniosek [I]: `func_800286D0` = „aktualizacja i narysowanie obiektu kamery/efektu (np. ujęcia po wypadnięciu z toru) jako obiektu 3D”: ruch z tłumieniem + dodanie do listy rysowania, o ile jest w odległości < 15000 od statku. Nie testowano w grze [N].

---

## Dodatek: `func_8001EE08(out, Px, Py, Pz, …A, B)` – rzut punktu na odcinek [V odczyt całości; interpretacja [I]; konwencja znaków [?]]

- Argumenty [V]: `a0` = wyjście (3×s32 pod `out+0/4/8`), `a1..a3` = punkt `P`, na stosie (w ramce wywołującego `+0x14/0x18/0x1C`) punkt `A`, (`+0x20/0x24/0x28`) punkt `B`. W wywołaniach z `func_8001DB1C`: `P = ship+0x44/48/4C`, `B = sekcja+0xC/0x10/0x14` (środek sekcji) [V]; `A` ustawiane wcześniej (nie sprawdzono skąd [?]).
- Algorytm [V]: trzy długości `func_8001CEC4`: `s1 = |P−A|`, `s0 = |B−A|`, `s2 = |P−B|`; gdy `s1 == 0` lub `s0 == 0` → wyjście bez zmian (nie zapisuje). Liczy `c = ((−s0² − (s1² + s2²)) << 12) / (2·s1·s0)` (dokładnie tak jak w kodzie 0x8001EF0C–0x8001EF24, znak/interpretacja prawa cosinusów [?]), `ang = func_8001CF18(c)` (arcus cosinus z tablicy), `sin = func_80014C80((ang<<14)>>16)` (tablica sinusów 4096 pozycji), `t = (sin·s1) >> 12`, wyjście `out = A − (B−A)·t / s0` po osiach (x, y, z) [V].
- Wniosek [I]: wynik to punkt na prostej AB wyznaczony z długości trójkąta A-B-P – czyli (w przybliżeniu) **rzut P na odcinek AB** (stopa wysokości). Użyte w kamerze (`CamHandler_A`), `func_8001B9B4`, `func_8001CFD0` i w statkach (`func_8001DB1C`, `func_80020F30`). Dokładna poprawność znaków – **nie testowana [N]**; `func_80014C80` (sinus z tablicy `0x8008B6B0` = `lui 0x8009 −0x4950`, `u16`, `>>2` po rozszerzeniu znakiem), `func_8001CF18` (acos, tablica `0x8008FB00`) – tablice nie zrzucone [?].

---

## Dodatek: `func_80027B20` – wyjście ze stanu (0x80027D24–0x80027F98) i KOREKTA wcześniejszego „~16,7 s” [V odczyt]

- Co wywołanie: `ship+0xE4 −= 1` i **zerowanie prędkości `ship+0x54/0x58/0x5C = 0`** (0x80027D24–0x80027D38) [V]. Jedyne porównanie `ship+0xE4` w tej funkcji to `== 0x1F4 (500)` (0x80027C98–0x80027CA0, blok inicjalizacji punktu docelowego `a3`+…, w tym `+4 = (y1+y2)/2 − 0x7D0`) [V]; **nie znaleziono warunku „`ship+0xE4 ≤ 0` → koniec”** w tej funkcji [V skan wydruku 0x80027B20–0x80027F98].
- **Wyjście** (0x80027F34–0x80027F88) [V]: gdy `ship+0x10 & 1` oraz długość wektora `(sp+0x20..0x28)` (różnica pozycji statku i punktu docelowego/środka sekcji: `ship+0x4C − sekcja+0x14` itd.) `< 0x640 (1600)`: `ship+0x104 = 0x8002033C` (powrót do callbacku gracza), **`ship+0xE4 = 0x5A (90)`**, `ship+0x10 &= ~0x401` [V].
- **Zatem poprzedni wniosek „~500 kroków ≈ 16,7 s maks.” jest niepoprawny/niepotwierdzony**: licznik `+0xE4` jedynie maleje (od 500), a o wyjściu decyduje odległość `< 1600` i bit `+0x10 & 1`; po wyjściu `+0xE4 = 90` odpowiada gałęzi „`ship+0xE4 == 0x5A`” w `func_8002033C` (pkt 6 tamtego opisu: próg przepustnicy) [V]. Wcześniejsze zdania o „~16,7 s” w tym dokumencie zostały już poprawione [V].
- Czas trwania stanu w praktyce – **nieznany [?]**, nie testowano w grze [N].

---

## Dodatek: `func_80040A14(a0 = tablica statków, a1 = indeks statku)` – wybór broni przy podniesieniu pickupu, początek (0x80040A14–0x80040D00) [V odczyt; reszta (~725 instr.) nieczytana [?]]

(Grep po docs: funkcja nie opisana wcześniej; doc 13 wymienia „obsługę zbierania broni” jako brakującą.)
- **Wyjście bez efektu** [V], gdy: (a) `a1 == 0x800A5E2C` (gracz 1) i `word 0x800AA010` (`lui 0x800B −0x5FF0`) ≠ 0; (b) liczba graczy (`0x800C5B30`) ≥ 2 i `a1 == 0x800A9F8C` (gracz 2) i `word 0x800AA014` (−0x5FEC) ≠ 0; (c) ≥ 3 graczy i `a1 == 0x800A9F90` i `word 0x800AA018` (−0x5FE8) ≠ 0; (d) 4 graczy i `a1 == 0x800A9F94` i `word 0x800AA01C` (−0x5FE4) ≠ 0; (e) `word 0x800AA088` (−0x5F78) == 1; (f) statek już ma broń (`ship+0xBE ≠ 0`). Znaczenie czterech słów 0x800AA010..1C (zapewne „gracz ma blokadę podnoszenia”) [?].
- `s4` = halfword per gracz: `0x800AA0C0` (gracz 1, −0x5F40), `0x800AA0D6` (−0x5F2A, gracz 2), `0x800AA0D8` (−0x5F28, gracz 3), `0x800AA0E0` (−0x5F20, gracz 4) – używane do warunków poniżej (sens [?]).
- Tryb `g_gameType == 6` i `frontendOptions+0x15 != 1` (warianty 2–4 z poprzednich dodatków): wybór zależy od rekordu `*(frontendOptions+0x64) + 0x34·(bajt frontendOptions+0x16)` (pole `+0xC`): jeśli 0 → skok do 0x800414F8 (zapis wyniku); jeśli wariant (`+0x15`) == 4 i `a1 ∈ {1,2}` albo `a1 == +0x15` → `s1 = func_80040984(a1)` (**broń specjalna zespołu**, doc 13) i zapis [V]. W pozostałych przypadkach: `func_80020CF8` (klasa/prędkość AI), losowanie `func_80043AE8` (RNG), parzystość wyniku i warunki z `0x800A?` (tablica `0x80095CE0+4·a1`, `−0x4320`) – dalszy ciąg [?].
- Wynik zapisywany w 0x80041504/0x8004150C: `ship+0xBE = s1`, `ship+0xBF = s1` [V]; wcześniej (0x80041404–0x80041454) modyfikowane `word 0x80091E78` / `0x80091E7C` (flagi zajętości dwóch broni unikalnych – por. `func_80027514` zeruje je przy użyciu id 0x11/0x10) [V adresy; sens [I]]. Dźwięk `func_80014D38` na końcu (0x80041584) [V].
- Do rozpisania w kolejnych krokach: logika tablic prawdopodobieństwa wg pozycji (`func_80043AE8` % 10), warunki dla trybów 0/3/6 [?].

---

## Dodatek: `func_80040A14` – wybór broni z maski dozwolonych (0x80040CB4–0x80040F9C) [V odczyt kodu i tablicy skoków]

- Start [V]: `s0 = func_80043AE8() % 10` (mnożenie przez 0x66666667, 0x80040CC0–0x80040CF4), `s0` = indeks początkowy 0–9; pętla przez `jr` po tablicy skoków `0x80001BD0` (`lui 0x8000; +0x1BD0`, 10 wpisów, ROM `0x27D0`: `0x80040D1C, D58, D94, DD0, E0C, E48, E84, EC8, F04, F40` – kolejność rosnąca [V zrzut ROM]).
- Maska `m = *(*(frontendOptions+0x64) + 0x34·(bajt frontendOptions+0x16) + 0xC)` [V] (rekord 0x34 B na wybraną pozycję menu; `frontendOptions+0x16` = bajt z `0x80092390`). Dla indeksu `k` (0–9), jeśli bit `1<<k` w `m` jest ustawiony, kandydat to:
  - k0 (0x001) → broń **2**; k1 (0x002) → **1**; k2 (0x004) → **5**; k3 (0x008) → **3**; k4 (0x010) → **0xE**; k5 (0x020) → **0xC**; k6 (0x040) → **broń specjalna zespołu** (`func_80040984(a1)`); k7 (0x080) → **7**; k8 (0x100) → **9**; k9 (0x200) → **8** [V kod i zrzut tablicy skoków].
- Gdy bit nie jest ustawiony → `s0 += 1` (po k9: `s0 = 0`) i próbuje następnego; gdy kandydat `== ship+0xBF` (poprzednia broń, anty-powtórka) → też następny indeks (z zawinięciem 9→0); w przeciwnym razie → zapis `ship+0xBE = ship+0xBF = kandydat` (0x800414F8) [V].
- Wniosek [I]: w trybie `g_gameType==6` (warianty 2–4) tabela „co wolno wylosować” jest per-poziom w danych menu (rekord +0xC); maska zawiera zbiór dozwolonych broni (np. tylko wybrane przedmioty). Wartości masek z ROM nie odczytane [?]; nie testowane w grze [N].

---

## Dodatek: `func_80040A14` – losowanie ważone broni wg pozycji (0x80040FB4–0x800414F8) [V kod + zrzut ROM]

- **Kolejność pozycji wag** (wspólna dla wszystkich tabel i dla masek z poprzedniego dodatku) [V]: `[broń 2, 1, 5, 3, 0xE, 0xC, specjalna zespołu, 7, 9, 8]`. Uwaga: przedostatnia waga daje broń **9**, a „reszta” (ostatni przedział) daje broń **8** (0x80041318: `bgez` z `s1=8` w delay slocie, wpadnięcie przez `j` z `s1=9`) [V].
- Losowanie [V]: `r = func_80043AE8() % 100` (mnożenie przez 0x51EB851F), potem kolejne odejmowanie wag bajtowych; pierwszy przedział, w którym wynik < 0, wybiera broń (wagi sumują się do 100).
- **Zestaw wag A** (ROM `0x80091F18`, 3 klasy po 10 bajtów; używany, gdy bajt `0x800AA020 == 2`) [V]:
  - klasa 0: `15, 30, 10, 20, 0, 0, 5, 0, 0, 20`; klasa 1: `15, 15, 15, 10, 5, 5, 5, 10, 10, 10`; klasa 2: `20, 10, 5, 0, 5, 5, 10, 25, 20, 0`.
- **Zestaw wag B** (ROM `0x80091F38`; gdy `0x800AA020 == 3`) [V]: klasa 0: `23, 32, 0, 23, 0, 0, 2, 0, 0, 20`; klasa 1: `20, 20, 0, 15, 5, 5, 2, 10, 10, 13`; klasa 2: `25, 16, 0, 0, 5, 5, 4, 25, 20, 0`. W zestawie B po wylosowaniu: „broń 8” może być przydzielona tylko raz (`byte 0x80091F00`), a przy ostatnim przedziale wynik = `((reszta) >> 12) & 8` [V; sens [?]].
- **Wybór klasy `s2` (0–2)** [V kod 0x8004106C–0x800411DC]: `s6` = liczba statków bez flagi `+0xB0 & 0x8000` (czyli „w rankingu”); `s4` = halfword gracza (`0x800AA0C0/0D6/0D8/0E0`, miejsce/pozycja – baza 0/1 nie ustalona [?]). Dla `s6 < 7`: `s2 = ((s6>>1) < s4) ? 2 : 0`; dla `s6 ≥ 7`: `s4 < 4 → 0`, `s4 > s6−3 → 2`, inaczej `1` [V]. Dla `0x800AA020 == 3` osobne mapowanie wg `s6` (1,2,3,4…, 0x80041130–0x800411D8) [V, nierozpisane [?]]. Intencja [I]: **lider dostaje słabszą broń, ostatni silniejszą** (catch-up) – ale tego nie weryfikowano w grze [N].
- **Specjalne** [V]: gdy wylosowana „specjalna” (`func_80040984`) = 0xF i liczba graczy = 4 → zamiana na broń 2; = 0x11 – tylko jeśli `word 0x80091E78 == 0` (zajmuje go ustawiając 1; inaczej bierze poprzednią `ship+0xBF`); = 0x10 – analogicznie z `word 0x80091E7C` – czyli **te dwie bronie mogą być w posiadaniu tylko jednego statku naraz** (zwalniane w `func_80027514` przy użyciu, doc 13) [V kod; sens [I]].
- Dla `0x800AA020` ≠ 2 i ≠ 3 (0x800414E8) brak losowania z tabel – tylko porównanie `s1` z `ship+0xBF` (`s1` inicjalnie 0, jego rola w tej ścieżce – **[?]**); wartości `0x800AA020`: 2 = tryb wariantów menu (zapis przez func_80055204…), 3 [?] [V kod, sens [?]].

---

## Dodatek: miejsca graczy `0x800AA0C0/0D6/0D8/0E0` i `func_80030A1C` (miejsce statku) [V odczyt; uzupełnia [?] z losowania broni]

- Zapis [V]: w `func_8002D350` (0x8002EAC8/EAF8/EB24/EB4C): `halfword 0x800AA0C0` (gracz 1, indeks `0x800A5E2C`), `0x800AA0D6` (gracz 2, `0x800A9F8C`), `0x800AA0D8` (gracz 3), `0x800AA0E0` (gracz 4) `= func_80030A1C(tablica statków, indeks statku)` – czyli **miejsce statku w wyścigu**.
- `func_80030A1C(ships, idx)` [V]: zwraca liczbę 1-bazową (`s4` startuje od 1): +1 za każdy inny statek (z 15; pomijani: ten sam, ze `+0xB0 & 0x8000`, oraz statki z tabeli `0x800969D0` = trzy „zablokowane” miejsca), który jest „przed” statkiem: porównanie `ship+0xB4` (gdy różne: większe = przed; `ship+0xB4` = klucz postępu na torze, doc 11/24/30 [V]; ten opis `func_80030A1C` dubluje doc 24), przy równych – porównanie rzutów (kąty `func_8001CC94`, sinus `func_80014C80`, długości `func_8001CEC4`) względem początku sekcji. Jeśli `idx` jest na liście `0x800969D0[0..2]` zwraca `indeks listy + 1` (1, 2 lub 3). Startowe `s4` = 1…4 zależnie od zajętych miejsc w `0x800969DC` [V kod, logika tej tabeli [?]]. Tabela `0x800969DC` zapisywana w `func_8006C678` [V doc 03].
- **Wniosek dla losowania broni** [V]: miejsce jest **1-bazowe** (1 = prowadzący); w `func_80040A14` miejsce 1–3 → klasa 0 (przy `s6 ≥ 7`), miejsce > `s6−3` → klasa 2, reszta klasa 1 (zob. poprzedni dodatek). Tym samym **lider dostaje wagi klasy 0** (więcej broni 1, 3, 9; mniej 7/8), a ostatni klasy 2 (7/8 – patrz wagi) [V]; interpretacja siły broni [I].

---

## Dodatek: `func_800402CC(statki, pickupy, liczba)` – podnoszenie pickupów broni [V odczyt całości (244 instr.); drobne pola [?]]

(Grep po docs: funkcja opisana tylko w tabeli doc 04 – ten dodatek to pierwszy opis.) Wołana z `RaceUpdate` [V doc 04].
- **Dane** [V]: `a0` = tablica statków, `a1` = tablica pickupów po **0x10 B** (`+0` wskaźnik sekcji toru, `+4` u16 flagi (0x2 = lewy pad, 0x8 = prawy pad), `+6` u16 faza animacji, `+8` s32 licznik odnowienia, `+0xC/0xD/0xE` kolor RGB), `a2` = liczba pickupów. Rekord sekcji (`*(0x8008A98C+0x1C) + 0x14·(s16)sekcja+0x8E`) ma bajt `+0xF`: bit 0x1 = początek, **0x2 = pad dla statku z `ship+0x10 & 0x20` ustawionym, 0x8 = pad dla statku z tym bitem wyczyszczonym**; kolor pada zapisywany w `rekord+0x10..0x12` (bytes) [V].
- **Pętla po 15 statkach** [V]: pomija statki z `ship+0xB0 & 0x8000`. Statek podnosi pad, gdy: bit padu zgodny z bitem boku `ship+0x10 & 0x20`, `pickup+0` == `ship+0x8` (ta sama sekcja) i `pickup+8 ≥ 0` (dostępny). Skutek: `pickup+8 = −10` (0xFFFFFFF6) [V], a następnie:
  - **gracz** (`ship idx == 0x800A5E2C / 0x800A9F8C / 90 / 94`): jeśli `ship+0xBE == 0` → dźwięk `func_80014D38(0x22, 0xC0, 0xF, 0xF, 0x100)`; potem `byte 0x80091C24 ≠ 0` (cheat „następna losowa broń”, doc 14) → `func_80043A08` (losowanie bez wag), inaczej **`func_80040A14`** (losowanie ważone z poprzednich dodatków); jeśli `ship+0xBE ≠ 0` – nic (statek już ma broń; pad mimo to zużyty [V kolejność kodu]);
  - **AI**: `func_800415BC(tablica, indeks)` (osobna funkcja losowania dla AI, nieczytana [?]).
- **Odnowienie i kolor (po pętli)** [V]: gdy `pickup+8 ≥ 0` kolor = `0x80 + (sin/cos(faza) >> 5)` na trzech kanałach (przesunięte fazy: `func_80014C5C(faza)`, `func_80014C80(faza)`, `func_80014C5C(−faza)`), obcięty do 0xFF; gdy `< 0` kolor = 0x80 (szary); `pickup+8 += 1` dopóki < 0 (czyli **pad odnawia się po ~10 wywołaniach, 1/3 s przy 30 Hz [I]**); `faza += 0x20` na wywołanie; kolor przepisywany do rekordu sekcji (`+0x10..0x12`) dla padów lewego (0x2) i prawego (0x8) [V].
- Uwaga [I]: licznik zerowany przy podniesieniu jednym statkiem – inny statek w tym samym kroku logiki nie może go podnieść; w pętli statków kolejność indeksów decyduje (statek o niższym indeksie ma pierwszeństwo) [V z kodu, sens [I]]. Nie testowano w grze [N].

---

## Dodatek: `func_800415BC(statki, indeks)` – losowanie broni dla AI [V odczyt całości + zrzut ROM; sens „brak broni” [I]]

- **Bramki** identyczne jak w `func_80040A14` (gracz + słowa 0x800AA010..1C, `0x800AA088 == 1`) [V]. Dodatkowo: gdy `(s16)ship+0xB2 > 0` (odliczanie AI) → `ship+0xBE = ship+0xBF = 0` i wyjście (statek AI w tym stanie traci przedmiot) [V]; gdy `ship+0x10 & 0x4000` → wyjście [V].
- Klasa pozycji `s1` (0–2) liczona tak samo jak dla gracza (`func_80030A1C`, `s6` = liczba statków w rankingu, progi `s6<7`: `(s6>>1) < miejsce → 2`; inaczej `miejsce<4 → 0`, `miejsce>s6−3 → 2`, reszta 1) [V].
- Losowanie: `r = rand % 100`, odejmowanie wag bajtowych z tabeli wybranej przez **klasę prędkości `halfword 0x800A10C0`** (0 → osobna ścieżka 0x800417B4, 1, 2, 3 → trzy dalsze ścieżki) [V]. **ROM**: `0x80091F58` (klasa prędk. 0), `0x80091F78` (1), `0x80091F98` (2), `0x80091FB8` (3); w każdej 3 zestawy po 10 bajtów wg `s1`; **wszystkie cztery tabele identyczne** [V zrzut]:
  - `s1 = 0` (czołówka): `20, 25, 10, 20, 0, 0, 15, 0, 0, 10`
  - `s1 = 1`: `15, 15, 10, 10, 0, 5, 30, 0, 10, 5`
  - `s1 = 2` (ogon): `15, 10, 5, 0, 0, 5, 50, 0, 15, 0`
- **Mapowanie przedziałów → przedmiot** [V, uwzględnione efekty delay slotów]: w0 → **2**, w1 → **1**, w2 → **5** tylko gdy liczba graczy (`0x800C5B30`) == 1, inaczej 0 (brak), w3 → **3**, w4 → 0, w5 → **0xC**, **w6 → 0 (brak broni, mimo największej wagi dla ogona)**, w7 → 0, w8 → **9**, reszta → **8** gdy `reszta − w9 < 0`, inaczej 0.
- Zapis: `ship+0xBE = ship+0xBF = wynik` [V].
- Wniosek [I]: AI używa tylko broni 1, 2, 3, 5, 0xC (zgodne z `func_80020F30`, doc 58 wyżej: obsługa itemów 1,2,3,5,12), a 9 i 8 – zależnie od dalszych warunków; **przedział w6 (15/30/50 %) = „brak broni”**, więc słabsze AI z końca stawki częściej nie dostaje nic [I – nie obserwowano w grze, N]. Brak specjalnych broni zespołu dla AI w tej ścieżce [V].

---

## Dodatek: słowa `0x800AA010/14/18/1C` (blokada podnoszenia broni gracza) – kto zapisuje [V odczyt `func_8006C130`; znaczenie [I]]

- **Zapisy** [V skan wszystkich plików]: tylko w `func_8006C130` (0x8006C2BC → `0x800AA010`, 0x8006C398 → `0x800AA014`, 0x8006C474 → `0x800AA018`, 0x8006C550 → `0x800AA01C`) oraz zerowanie wszystkich czterech słów w pętli 0x8006C204 (wykonywane, gdy `(s16)0x800AA03C ≤ a3`, wszystkie słowa dla aktywnych graczy ≠ 0 i wszystkie bajty `0x80095A18+p == 2` (`lui 0x800A; addiu −0x45E8`) – dokładny sens [?]) [V kod]. Wartość zapisu: 1 (lub `a0` = 0/1 zależnie od `ship+0xB0 & 4`).
- Warunek dla gracza 1 (analogicznie dla 2–4 z `0x800A9F8C/90/94`) [V]: statek gracza ma `ship+0xB0 & 0x8000` (wyłączony z rankingu / ukończył lub odpadł) **oraz** `ship+0x10 & 0x40` – wtedy czyści `ship+0x10 &= ~0x44`, ustawia wskaźnik trybu kamery gracza (`0x800A1044`/`0x800A5E18`/…) na `0x8001B7C4` (gdy liczba graczy ≥ 3) lub `0x8001B968`/… zależnie od `ship+0xB0 & 4`, zapisuje `halfword (s1+0x12) = 1` w strukturze argumentu `a1` (`s1`) i **`0x800AA010 = 1`** [V].
- Wniosek [I]: `0x800AA010+4p` = „gracz p zakończył wyścig / jest poza grą – nie może już podnosić broni” (zgodne z bramką w `func_800402CC`→`func_80040A14`/`func_800415BC`, gdzie przy wartości ≠ 0 podniesienie jest ignorowane) – **nie potwierdzone w grze [N]**; dokładne znaczenie `ship+0xB0 & 0x8000` („koniec wyścigu” vs „wyeliminowany”) [?].
- Dodatkowo [V]: gdy `byte 0x800AA020 == 2` (i arg. `a1 == 0`), `halfword 0x800AA03C` jest zwiększany o 1 (0x8006C65C–0x8006C668; `0x800AA03C` zerowany w 0x8006C66C, 0x8006CB2C i 0x8005BD60) – sens licznika [?].

---

## Dodatek: bajty `0x80095A18+p` – stan „gracz ukończył wyścig” [V kod; nazwa [I]]

- `func_8006C130`, po ustawieniu `0x800AA010+4p = 1`, zapisuje **`byte 0x80095A18+p = 2`** (0x8006C2CC dla gracza 1; `+1` @0x8006C3A8, `+2` @0x8006C484, `+3` @0x8006C560), wywołuje `func_80049E20` (nieczytana [?]), ustawia `halfword 0x80095C68 = 0xF` (`lui 0x800A −0x4398`) i woła `func_80030D78(statki, 0)` (nieczytana [?]) [V].
- Zatem **jednocześnie** z blokadą podnoszenia broni gracz dostaje stan `2` w `0x80095A18+p` – w pętli 0x8006C1B8 sprawdzane, czy **wszyscy gracze** mają `2` (wtedy zerowane są cztery słowa blokady `0x800AA010..1C` i `halfword (s1+0x1A) = 0`) [V].
- Wniosek [I]: `2` = „gracz p zakończył wyścig (jest w stanie końcowym)”; blokada `0x800AA010+4p` = „nie podnosi broni po ukończeniu”; gdy wszyscy gracze skończyli, blokady są zdejmowane (np. przed ekranem wyników/restartem). **Nie testowane [N]**; funkcje `80049E20`, `80030D78` i `0x80095C68` [?].

---

## Dodatek: `func_80030D78` i `func_80049E20` w momencie ukończenia wyścigu [V odczyt; `func_80030D78` już w doc 75]

- **`func_80030D78(statki, p)`** – doc 75 (już opisana): kopiuje 5 czasów okrążeń `ship+0xD0+4·i` zaokrąglonych w dół do wielokrotności 6 (`n/6·6`, mnożenie przez 0x2AAAAAAB) do tabeli `0x800A10C8 + 0x10·i + 4·p`; statek wg `p` (0 = `0x800A5E2C`, 1/2/3 = `0x800A9F8C/90/94`) [V ponowna weryfikacja kodu 0x80030D78–0x80030E30]. Wołana z `func_8006C130` z `p = 0` tuż po ukończeniu wyścigu przez gracza 1 (0x8006C2E0) [V].
- **`func_80049E20(port)`** [V]: gdy `byte 0x800923C9 == 0`: `PakLock`; dla `port == −1` pętla po 4 portach (bit `n` w bajcie `0x8008A9F0` ≈ „kontroler z pakietem”, `*(0x800BEF40+4n) ≠ 0`) wywołuje `func_800777E0`/`func_80077390` (operacje na pakiecie, wzorzec: zatrzymanie wibracji) na buforze `0x800BEDA0+0x68·n`; dla `port ≥ 0` tylko dla tego portu; na końcu `PakUnlock`. **Rola [I]: zatrzymanie wibracji (Rumble Pak) przy końcu wyścigu**; nie czytano `func_800777E0/77390` [?], nie testowano [N].

---

## Dodatek: `func_8006C130` – całość i koniec (0x8006C5BC–0x8006C5EC) [V odczyt całej funkcji (304 instr. po filtrze)]

- **Struktura** [V]: (1) początek 0x8006C130–0x8006C220: gdy `(s16)0x800AA03C ≥ a3` – blok zdejmowania blokad (wszyscy gracze mają blokadę `≠0` oraz bajty `0x80095A18+p == 2` → zero w czterech słowach `0x800AA010..1C` i `halfword (a1+0x1A) = 0`); (2) cztery **identyczne bloki dla graczy 1–4** (0x8006C238–0x8006C2E4, …–0x8006C3A4…, …–0x8006C484…, …–0x8006C574), każdy z `func_80049E20(port)` (stop wibracji), `byte 0x80095A18+p = 2`, `func_80030D78(statki, p)` i `halfword 0x80095C68+2p = 0xF` (0x8006C2E4 → `−0x4398`, … gracz 4 `−0x4392`); (3) **koniec**: jeśli **wszyscy** gracze (`0x800C5B30` ≥ 1) mają `byte 0x80095A18+p == 2` i `word 0x800AA038 == 0` → **`word 0x800A5E28 = 1`** (0x8006C5D8) [V].
- `0x800A5E28` jest czytane przez `RaceUpdate`/`func_8006CD1C` i zapisywane przez `func_8006E880` (doc 03/04) – więc najpewniej **flaga „wszyscy gracze skończyli wyścig → przejście do ekranu końcowego”** [I; `func_8006CD1C` – doc 04: `g_gameType:w`, `8008A97C:w`].
- Warunek wejścia do bloku gracza `p` [V]: `ship[p]+0xB0 & 0x8000` (wyłączony z rankingu) i `ship+0x10 & 0x40` (tylko wtedy czyści `ship+0x10 &= ~0x44`, ustawia kamerę wg liczby graczy i zapisuje blokadę; dla `0x800C5B30 < 2` ścieżka graczy 2–4 pomijana).
- Otwarte [?]: skąd pochodzi flaga `ship+0xB0 & 0x8000` przy ukończeniu (doc 57 „tablica eliminacji” opisuje ustawienie przy eliminacji; ukończenie wyścigu – nie sprawdzono, czy to ta sama flaga); `word 0x800AA038` (zerowany/ustawiany w `RaceUpdate`, `func_8002D350`); `func_8006CD1C`. Nie testowano w grze [N].

---

## Dodatek: `func_8006CD1C(a0 = struktura wyjściowa)` – koniec wyścigu / wyjście [V odczyt całości (37 instr.); nazwy wejść [I]]

(Grep po docs: wcześniej tylko w tabelach 03/04.) Wołana z `RaceUpdate` [V doc 04].
- Wejście [V]: `halfword 0x80095D24` (`lui 0x800A −0x42DC`) porównywane z **`0x1000`** (wartość bitowa; zapewne przycisk Start gracza 1 w słowie wejścia [I, N]) oraz `ship[gracz 1 = 0x800A5E2C]+0xB0 & 0x8000` (gracz 1 wyłączony z rankingu) i `word 0x800A5E28` (flaga „wszyscy skończyli”, z `func_8006C130`).
- **Warunki wykonania** [V]: (A) `0x80095D24 == 0x1000` **i** statek gracza 1 ma `+0xB0 & 0x8000`, **albo** (B) `word 0x800A5E28 ≠ 0` (wszyscy gracze skończyli).
- **Skutek** [V]: `byte (a0+0xC) = 0x63 (99)`, **`g_gameType (0x800AA024) = 0x63 (99)`**, a przy `0x800A5E28 ≠ 0` także `word 0x8008A97C = 1`; zawsze `word 0x800AA038 = 1` (znacznik „obsłużono koniec”, zapobiega ponownemu ustawieniu `0x800A5E28` w `func_8006C130`). Gdy żaden warunek nie zachodzi – wyjście bez zmian (zwraca 0).
- Wniosek [I]: **`g_gameType == 99` = stan „wyjście z wyścigu / przejście do menu końcowego”** (doc 03: wartości 0, 1?, 3, 6 – dodać 99 [V]); wartość odczytywana przez `RaceUpdate` kończy pętlę wyścigu [?]. Nie testowano w grze [N].

---

## Dodatek: kto ustawia `g_gameType = 0x63` [V grep stałej 0x63 w RecompiledFuncs; konsument [?]]

- **Zapisy 0x63 do `g_gameType` (`0x800AA024`)** [V]: `0x8006CCF8` (w sekwencji zapisującej `byte 0x800AA020 = 2` i ustawiającej `g_gameType = 0x63`, o ile nie równe 4), `func_8006CD1C` (0x8006CD70/CD84), `func_8006CDB0` (0x8006CF40, 0x8006CF8C – po zapisach `word 0x800AA038 = 2` i `halfword 0x8008A986 = 3` (`lui 0x8009 −0x567A`)), `0x8006DABC` oraz `func_8006E1B0` (menu pauzy/wyboru – 0x8006E6D4, 0x8006E6F8, 0x8006E76C: tu zapisywany jest też **`byte (struktura menu +0xC) = 0x63`**) [V]. Wszystkie to ścieżki „wyjdź z wyścigu / przejdź dalej” (menu końcowe, pauza → Quit) [I].
- **Czytelnik wartości 0x63**: bezpośrednie porównanie z 0x63 przy ładowaniu `g_gameType` **nie znalezione** (`addiu …, 0x63` w funkcjach wyścigu poza zapisami nie występuje; inne stałe 0x63 – 0x800345EC/351C4/35430/4D67C, `sltiu 0x63` w 0x80022ED0 – to niepowiązane użycia [V]). Konsument jest więc zapewne ogólną gałęzią `g_gameType ≥ …`/`≠` w `RaceUpdate` lub `GameThread` – **do ustalenia [?]**.

### Uzupełnienie: odczyty `g_gameType` (`lw …,-0x5FDC` przy `lui 0x800B`) [V grep]

W `funcs_1/2/11/12` jest ok. 40 odczytów (np. 0x800113E8…0x800143A0, 0x8001B0BC, 0x8006B000…0x8006F34C, 0x800720C0/720F8). Sprawdzone porównania po załadowaniu [V]: z **1** (0x8006B000, 0x8006BE88, 0x8006C7F0), **6** (0x8006B1B0, 0x8006D618, 0x8006D838, 0x800720C0), **4** (0x8006CEC4), **3** (0x8006DBF0), **<2** (`sltiu`, 0x8006E488). **Porównania z 0x63 wśród nich nie ma** [V dla tych 11 miejsc; reszta nieprzejrzana [?]]. Wniosek [I]: 99 nie jest rozpoznawane jako osobny tryb, tylko jako „żaden ze znanych trybów” (0/1/3/4/6) – czyli ustawienie 99 zapewne wyłącza gałęzie wyścigu i pętla główna przechodzi dalej do następnego ekranu [N, do potwierdzenia w grze]. Tryb 4 pojawia się w `0x8006CCF0`/`0x8006CEC4` (znaczenie 4 [?]).

### Uzupełnienie: `g_gameType == 4` [V kod / I znaczenie]

- [V] `0x8006CCEC–CCFC`: po zapisie `byte 0x800AA020 = 2` kod ustawia `g_gameType = 0x63` **tylko gdy aktualnie ≠ 4** (przy 4 gałąź pomija zapis).
- [V] `0x8006CEC4`: w `func_8006CDB0` (obsługa menu, `s5` = struktura menu; sprawdza `halfword(s5+0x1A) ≠ 0`) przy `g_gameType == 4` czyta bajty `s5+0x3F` / `s5+0x40` (≠0 → dalsza obsługa wyboru, `halfword 0x8009BC68` (`lui 0x800A` −0x4398) porównywany z 1), przy innej wartości skacze do `0x8006D580`.
- [I] tryb 4 to prawdopodobnie osobny stan menu/ekranu wyniku (nie wyścig), chroniony przed nadpisaniem przez 99. Dokładna nazwa [?]. Brak testu w grze [N].

### Uzupełnienie: `func_80040984(a0 = idx statku)` – broń drużynowa [V; potwierdza doc 13 l.155]

Zweryfikowane od zera: tablica skoków ROM 0x27B8 (`0x80001BB8`), zespół = `a0/3` (mnożenie 0x55555556), wynik: zespół 0 → **0x10**, 1 → **0xF**, 2 → **0x11**, 3 → **0x13**, 4 → **0x12**. Jeśli `byte 0x800923F9 ≠ 0` i `a0 == word 0x800A9F94` (gracz 4), to `a0 := word 0x800A9F90` (gracz 3) – zob. doc 55. Poza zakresem 0..4 `a1` nie jest zmieniane (zwraca wartość z rejestru wejściowego [?]). Nic nowego względem doc 13; wpis tylko jako potwierdzenie [V].

### Uzupełnienie: końcówka `func_8006C130` (0x8006C32C–0x8006C5EC) [V]

Bloki graczy 1–3 po ukończeniu wyścigu (każdy ma taki sam kształt; blok 2 wymaga `numPlayers(0x800C5B30) ≥ 3`, blok 3 wymaga `numPlayers == 4`; statki z `0x800A9F8C/90/94`, warunek `ship+0xB0 & 0x8000`, `ship+0x10 & 0x40`):
- `ship+0x10 &= ~0x44` (zdjęcie bitów 0x40 i 0x4).
- **wybór kamery** (zapis do `0x800A5E18/1C/20` dla bloków 1/2/3): przy `numPlayers ≥ 3` → handler `0x8001B7C4` (`−0x483C`, kamera wieloosobowa, doc 04); przy `numPlayers < 3` i `ship+0xB0 & 0x4 == 0` → handler `0x8001B968` (`CamHandler_Wrap`, czyści bit 4, doc 04); gdy bit 0x4 w `+0xB0` ustawiony – handler bez zmiany. Wartość `a0` (1/2/3) idzie do `func_80049E20`.
- `halfword (s1+0x14/0x16/0x18) = 1`, `word 0x800AA014/18/1C = 1` (blokady broni), `byte 0x80095A19/1A/1B = 2`, `func_80030D78(ship, p)`, `halfword 0x8009BC6A/6C/6E = 0xF` (blok 1/2/3; `lui 0x800A −0x4396/−0x4394/−0x4392`).
- **Koniec funkcji**: pętla po `numPlayers` bajtów `0x80095A18[i]`; jeśli któryś ≠ 2 → wynik 0; jeśli wszystkie == 2 **i** `word 0x800AA038 == 0` → `0x800A5E28 = 1`.
- **Korekta adresu [V]**: wcześniej w notatkach figurował `0x80095C68`; poprawnie `lui 0x800A −0x4398` = **`0x8009BC68`** (gracz 1; +2 na gracza). Znaczenie 0xF [?]. Brak testu w grze [N].

### Uzupełnienie: halfwordy `0x8009BC68 + 2p` (p = gracz 0..3) [V zapisy/odczyty, znaczenie [?]]

- **Zapisy [V]:** (a) `func_80012760` @0x80013C78: `0x8009BC68 = halfword[0x800AAE08 + 2·idx_statku_gracza1] + 1` (tablica `0x800AAE08` = `lui 0x800B −0x51F8`, indeksowana indeksem statku; analogicznie dalej dla graczy 2–4 z `0x800A9F8C/90/94` – tu przejrzałem tylko gracza 1; wykonuje się, gdy `a2 == 0` [I z `bne a2,zero`, nie sprawdzone dokładnie]); (b) `func_8006C130` – przy ukończeniu wyścigu przez gracza p zapis **0xF** (zob. wyżej).
- **Odczyty [V]:** `func_80030E38` (≥ 10 miejsc 0x80031A14…0x80033004, porównania z liczbami przekształconymi `cvt.s.w` – prawdopodobnie część wyświetlania/HUD lub sortowania wyników) oraz `0x8006CEEC` (`func_8006CDB0`, wartość porównywana z 1 przy `g_gameType == 4`).
- **Znaczenie [?]:** wartość startowa = (zawartość tablicy 0x800AAE08)+1, przy ukończeniu 0xF=15. Nie udowodniłem, że to numer okrążenia; hipoteza „bieżące okrążenie / stan HUD gracza” [I, słaba]. Do sprawdzenia: zawartość `0x800AAE08` (kto zapisuje) i co `func_80030E38` robi z wartością.

### Korekta do poprzedniego dodatku (0x8009BC68+2p) [V]

Poprzedni opis „tylko gracz 1 / `a2 == 0`” był błędny: w `func_80012760` @0x80013C68–0x80013CBC `a2` jest **licznikiem pętli po slotach graczy** (0 .. N−1, `slt a2,t2`), a w każdej iteracji zapisuje się odpowiedni slot: iteracja 0 → `0x8009BC68 = h[0x800AAE08 + 2·ship_P1] + 1`, 1 → `0x8009BC6A` (statek P2 z `0x800A9F8C`), 2 → `0x8009BC6C` (P3), 3 → `0x8009BC6E` (P4), gdzie `h[]` to tablica halfwordów `0x800AAE08` indeksowana indeksem statku. Pętla jest zwykłą kopią wartości z tablicy statków do tablicy graczy, powiększoną o 1. **Kto wypełnia `0x800AAE08`**: wśród zapisów `lui 0x800B −0x51F8` nie znalazłem żadnego; jedyny sąsiad w docs 03 to `0x800AAE18` (s16, zapisywany w `LoadTrackObjects`, = element 8 tej tablicy [I]) [?]. Interpretacja „1-based miejsce/ranking” – hipoteza [I, niepewna]; nie potwierdzona.

### Uzupełnienie: tablica `0x800AAE08` = numer slotu gracza dla statku [V (część), reszta [?]]

W `func_80012760` (0x8001296C–0x80012AD0 przejrzane) tablica halfwordów `0x800AAE08[idx_statku]` jest wypełniana **numerem slotu gracza**: dla `numPlayers (0x800C5B30)`: 2 → statek P1 (`0x800A5E2C`) = 0, statek P2 (`0x800A9F8C`, `lui 0x800B −0x6074`) = 1; 3 → P1 = 0, P2 = 1, P3 (`0x800A9F90`) = 2; 4 → analogicznie z P4 (`0x800A9F94`) = 3 [V dla wariantów 2 i 3 graczy, wariant 4 graczy po 0x80012AF8 nieprzejrzany [?]]. Dla `g_gameType == 1` oba wpisy (statek P1 i statek wskazany przez `word 0x8008A974`) = 0; dla `g_gameType == 6` z `0x800C5B35 == 2` wpis P1 = 0. Reszta statków – wpisy z innej części funkcji (0x80012908 pętla `xori` po 15 statkach) [?].
Wniosek [I]: po pętli 0x80013C68 wartość `0x8009BC68+2p` ≈ **numer gracza liczony od 1** (`slot+1`), a nie okrążenie ani miejsce; poprzednia hipoteza „miejsce/ranking” zostaje **odrzucona** [I, zgodne z kodem]; 0xF zapisane przy ukończeniu wyścigu [V] to wtedy znacznik „ukończył” [?]. Brak testu w grze [N].

### Uzupełnienie: pętla `0x80012908` w `func_80012760` [V kod / I znaczenie]

- Przed pętlą (0x8001285C–0x800128A0): przeszukanie listy dwukierunkowej węzłów 0x9C B (pole `+0x4` = następny, `+0x98` halfword porównywany z wartością z tablicy `0x8008AE48+2·byte(t8+5)`, `lui 0x8009 −0x51B8`) – szuka węzła o danym identyfikatorze (≤ 5 kroków; przy `g_gameType` 1 lub 6 z `0x800C5B35 == 2` przechodzi do 21 węzłów) [V].
- Pętla 0x80012908–0x80012948 (15 przebiegów po statkach): zapisuje wskaźnik węzła do tablicy na stosie (`sp+0x58`) i **bajt `a0` przemiennie 0/1** (`xori a0,a0,1`) do `sp+0x98`; gdy `a0 == 0` pomija następny węzeł listy (`lw a3,4(a3)` dwukrotnie) [V].
- [I] Wygląda na przydział pozycji startowych statków (lewy/prawy rząd siatki startowej – przemienny bit 0/1); to są tablice **lokalne** (stos), więc **nie wypełniają `0x800AAE08`** [V]. Zatem statki niebędące graczami nie mają tam jawnych zapisów w tej funkcji (zostaje wartość z `.bss`, zapewne 0 [?]); dla odczytu `0x8009BC68+2p` liczą się tylko wpisy graczy [I]. Test w grze [N].

### Uzupełnienie: `func_80049E20(a0)` – dokładny przebieg [V kod / I znaczenie]

- Jeśli `byte 0x800923C9 ≠ 0` → wychodzi od razu (po zapisie rejestrów) [V].
- Woła `func_80049FB8()`; potem: **`a0 == −1`** → pętla po 4 slotach `i`; w przeciwnym razie tylko slot `a0`. Dla slotu `i`: gdy bit `i` bajtu **`0x8008A9F0`** (`lui 0x8009 −0x5610`) jest ustawiony **i** `word[0x800BEF40 + 4·i] ≠ 0` (`lui 0x800C −0x10C0`): `func_800777E0(0x800959D0, rekord_i, i)` a następnie `func_80077390(rekord_i)`; `rekord_i = 0x800BEDA0 + 0x68·i` (`lui 0x800C −0x1260`, rekordy po 0x68 B) [V]. Na końcu `func_80049FF8()` [V].
- [I] Struktura (maska bitowa „podłączone sloty”, tablica wskaźników i rekordy 0x68 B na slot) pasuje do obsługi kontrolerów/akcesoriów (Rumble Pak) – zgodne z wcześniejszym oznaczeniem „stop wibracji” [I]. Nazwy 800777E0/77390/49FB8/49FF8 [?] (nie rozpisane). Brak testu [N].

### Uzupełnienie: `func_800777E0` i `func_80077390` (biblioteka systemowa, wibracje) [V kod / I nazwy]

- `func_800777E0(a0 = kolejka komunikatów, a1 = rekord 0x68 B, a2 = kanał)` [V]: zapisuje `a0→rek+4`, `a2→rek+8`, `rek+0 = 0`, `byte rek+0x65 = 0x80`; wypełnia lokalny bufor 32 B wartością 0x80; woła `func_800851B0(a0,a2,0x400,bufor,0)` (zapis do akcesorium; przy wyniku 2 powtarza raz), potem `func_80077A70(a0,a2,0x400,bufor)` (odczyt; wynik 2 → 4); sprawdza, czy odczytany ostatni bajt bufora (`bufor[0x1F]`) = **0x80** (inaczej zwraca kod 0xB); na końcu wypełnia tablice w `0x800FB800/0x800FB7E0` (32 bajty =1/=0) i dalej inicjalizuje rekord (część końcowa funkcji nieprzeczytana [?]). Zgodnie z doc 01/04: `func_80077390` = silnik wył., `func_800774F8` = wł., `func_800777E0` = init (RumbleInit/ContRescan).
- `func_80077390(a0 = rekord)` [V]: woła `func_80077A00`, ustawia `byte 0x800FCA50 = 3`, `func_8007FB10`, `func_800769C0` ×2, kopiuje 0x25 B bloku statusu z `0x800FCAE0` i zwraca wynik (kod 0..4) wyliczony z bitów 0xC0 statusu; `func_80077A44` na końcu.
- [I] To kod **biblioteki systemowej N64** (zapis/odczyt 0x80 pod adres 0x400 = sygnatura Rumble Pak, odpowiada `osMotorInit` i operacji start/stop silnika). W porcie ta warstwa jest zastąpiona (RT64/SDL) – kod gry nie jest istotny dla zachowania wibracji w porcie [I]. Nazwy [?]. Brak testu [N].

### Uzupełnienie: `func_80030E38` (2752 instrukcji, HUD wyścigu) – pierwsze rozpoznanie [V przegląd / I znaczenie]

- Nagłówek [V]: 5 argumentów (`a0..a2`, `a3`, piąty `0x118(sp)` = `t5`); `t5` indeksuje **`word [0x800C5B20 + 0x28 + 4·t5]`** (opcje frontendu), wartość 0..8 wybiera gałąź przez tablicę skoków `0x80001738` (9 pozycji; wartość > 8 → `0x80031688`) [V]. [I] = tryb/układ HUD (np. ekranu gracza przy podziale) – nazwy [?].
- Wołane [V, 83 wywołania]: `func_8002B9E4` DrawTextBox ×21, `func_80035F1C` DrawTextSmall ×12, `func_80035C98` DrawText ×11, `func_8002CB40` DrawTextShadow ×10, `func_8002BCE8` ×10, `func_8002C018` (itoa) ×4, `func_8002B1E0` ×4, `func_80014D38` ×4, `func_8002B91C` ×3, `func_8003575C` ×2, `func_800364C0`, `func_8002C080`. Zatem funkcja głównie **rysuje teksty/liczby HUD** [V co do wywołań, I co do roli].
- Odczyty `0x8009BC68` (≥ 15 miejsc, np. 0x80031A14, 0x80031AB0, 0x80031B18, 0x80032130 …) [V]: wartość (`lh`) jest zamieniana na float (`cvt.s.w`) i porównywana z polami **rekordów po 0x2C B w tablicy `0x80094BE4`** (indeks = `byte(t0+0x16)`): `==` z polem `+0x10`, `≤` z polem `+0x20` [V]; po spełnieniu kopiuje 20 B z `0x800015FC` na stos i ustawia `word 0x80091E04 = 3`. [I] To wygląda na wybór komunikatu/wiersza HUD wg numeru gracza lub licznika; **konkretne znaczenie [?]** – potrzebna zawartość rekordów `0x80094BE4`. Brak testu [N].

### Uzupełnienie: rekordy `0x80094BE4` (stride 0x2C) z ROM i interpretacja `0x8009BC68` [V dane / I wniosek]

Odczyt z ROM (`rom = 0x88910 + (vram − 0x80087D10)`), 8 pierwszych rekordów [V]: słowa `+0x0/+0x4/+0x8/+0xC` = (1, 0x01000000, 1, 0x7FF), (8, 0x01000000, 4, 0), (2, 0x02000000, 2, 0x7FF), (1, 0x02000000, 6, 0), (8, 0x03000000, 3, 0x7FF), (4, 0x03000000, 5, 0), (2, 0x03000000, 7, 0x7FF), (8, 0x01000000, 4, 0); **float `+0x10` = 1.0** (rekordy 0–6), **float `+0x20` = 3.0** (rekordy 0–5), −1.0 (rekord 6); rekord 7: `+0x10 = 1950.0`, `+0x20 = 2160.0`; pola `+0x14/+0x1C/+0x24` = −1.0 / 2.0 / −1.0 (stałe).
Kod `func_80030E38` porównuje `(float)h[0x8009BC68]` z `+0x10` (`==`) i `+0x20` (`≤`) [V].
**Wniosek [I]**: dla slotu 0 wartość `0x8009BC68` = 1 przez cały wyścig (numer gracza 1), a po ukończeniu = 0xF = 15 (zapis `func_8006C130`); warunki `== 1.0` i `≤ 3.0` są więc prawdziwe tylko dopóki gracz jeszcze **nie ukończył** wyścigu – rekordy działają jak „pokaż element HUD/komunikat, dopóki gracz się ścigał”; po 0xF gałąź jest pomijana. Rekordy ≥ 6 (1950/2160) wyglądają na inną klasę (zakres czasu/pozycji?) [?]. Nie potwierdzone w grze [N].

### Uzupełnienie: skąd indeks rekordu `0x80094BE4` w `func_80030E38` [V częściowo]

- `t0` w `func_80030E38` = `0x800C5B20` (frontendOptions, `0x800316DC`) [V]; `lbu 0x10(t0)` = numPlayers (`t1`), `lbu 0x15(t0)` = wariant, **`lbu 0x16(t0)` = indeks rekordu `0x80094BE4`** (rekord = indeks·0x2C) [V].
- Blok z rekordami (0x800319C4–…) wykonuje się tylko dla **`g_gameType == 6`** (tryb menu wariantów) [V]; w nim `byte +0x16 == 6` jest porównywany osobno (`0x800319E4`) [V]. Zgodne z doc 58 wcześniej: `+0x15` = wariant 1–4, `+0x16` = nowe pole [?].
- Zapisy `sb …,0x16(reg)` w `funcs_11.c` (rejestr bazowy **nie zweryfikowany** jako frontendOptions [?]): 0x8006AFBC, 0x8006BFEC (=0), 0x8006E3F0, 0x8006E418, 0x8006E484, 0x8006E800 (=0) – wszystko w obsłudze menu (`func_8006AF…`, `func_8006E1B0`) [V adresy]. Do ustalenia, który to frontendOptions i jakie wartości [?]. Brak testu [N].

### Korekta: zapisy `sb …,0x16(reg)` w menu NIE są zapisami `frontendOptions+0x16` [V]

Sprawdzenie rejestru bazowego: w `func_8006E1B0` (0x8006E3F0/E418/E484) baza `s1` to **struktura stanu menu** (pola `+0x0` word, `+0x10`, `+0x16` = 1/…, `+0x17`, `+0x18` = 2/1, `+0x19`), a w 0x8006AFBC baza `a0` to inna struktura inicjowana tam (`+0x14 = 1`, `+0x16 = 1`). Dlatego adresy z poprzedniego wpisu („kto zapisuje `+0x16`”) **nie dotyczą** `0x800C5B20+0x16`; poprzedni wniosek o autorze indeksu rekordu `0x80094BE4` **wycofuję** [V]. Kto zapisuje `frontendOptions+0x16` (= byte `0x80092390` wg wcześniejszych notatek [?]) – nadal [?].

### Uzupełnienie: `frontendOptions+0x16` [V]

Skan wszystkich funkcji (`addiu …,0x5B20` jako baza → `sb …,0x16(baza)` w oknie 120 instrukcji) znalazł **dokładnie 4 zapisy**: 0x800552A0, 0x800554EC, 0x80055734, 0x80055980 – czyli cztery funkcje wariantów (`func_80055204/8005544C/80055694/800558E0`), w których `+0x15` = 1/2/3/4 (`sb s5/s1/v1 → +0x15`) i **`+0x16 = byte[0x80092390]`** (`lbu …,0x2390` przy `lui 0x8009`). Potwierdza wcześniejszą notatkę [V]. Zatem indeks rekordu `0x80094BE4` w HUD (`func_80030E38`, tryb `g_gameType == 6`) to **zawartość bajtu `0x80092390` w chwili wyboru wariantu** [V]; kto zapisuje sam `0x80092390` [?] – następny krok. Brak testu [N].

### Uzupełnienie: zapisy do bajtu `0x80092390` [V adresy / I znaczenie]

Skan `sb …,0x2390(reg)` we wszystkich funkcjach: 9 zapisów – **menu**: 0x8005332C (`func_8005318C`), 0x80053778 (`func_800539A0`), 0x80053B48, 0x80053F98 (funkcje w `funcs_8`, okolice 0x800539A0–0x80054014), 0x8005C820, 0x8005CAD4 (`func_8005C770/8005CA30`, `funcs_9`), zerowania 0x8005BF24 i 0x8005BFB0 (`funcs_9`, wejście do ekranu), oraz 0x80063FB0 (`funcs_10`, okolice `0x80063F70`). Dla 8 pierwszych poprzedzające `lui $v0, 0x8009` potwierdza adres bazowy `0x80092390`; dla 0x80063FB0 baza **niezweryfikowana** [?].
[I] Bajt `0x80092390` to **indeks wybranej pozycji menu** (kursor/wybór) zapisywany przez obsługę pada na ekranach menu i zerowany przy wejściu do ekranu; w czterech funkcjach wariantów jest kopiowany do `frontendOptions+0x16`. Z tego: rekord HUD `0x80094BE4[+0x16]` w trybie 6 = **numer wybranej pozycji menu** [I]. Nie sprawdzono w grze [N].

### Uzupełnienie: `func_8005318C` (nawigacja menu – częściowo) [V fragmenty / I znaczenie]

- Odczyt pada [V]: progi drążka analogowego **±0x1E (30)** (`slti a0,0x1F` / `slti a0,−0x1E`); halfword stanu przycisków `0x800C5904` (`lhu 0x5904`) testowany maskami **0x800** (góra), **0x200** (lewo) i **0x100** (prawo) w kolejnych blokach (przy `0x100` wywołuje `a0=0x1A, a1=0xFF, a2=0xF` – dźwięk menu `PlaySfx`?) [V maski i argumenty; nazwy kierunków wg standardowej maski padów libultra: `0x0800` = D-Up, `0x0400` = D-Down, `0x0200` = D-Left, `0x0100` = D-Right [Z]; że ta funkcja czyta właśnie D-pad, a nie inny układ, nie sprawdzono [?]].
- `byte 0x80092390` jest zapisywany po wciśnięciu „góra” (0x8005332C: `sb a0` po pętli przeszukiwania pozycji z wartością `−1` jako znacznikiem końca) oraz porównywany z 0 przy „lewo/prawo” (blokady skoku na pozycji 0) [V].
- Pełny automat przejść (ile pozycji, które zablokowane) nie rozpisany [?]; funkcja ma 517 instrukcji. Brak testu [N].

### Uzupełnienie: `func_80023FEC` (collide.c, 545 instrukcji) – początek [V przegląd ~330 z 545 instrukcji / I znaczenie]

- **Argumenty [V]:** `a0`, `a1` = indeksy dwóch statków (`s2`, `s3`), `a2` = tablica wskaźników modeli/obiektów (`s5`), `a3` = baza tablicy statków (`s1`; adres rekordu = `a3 + idx·0x108`). Ramka stosu 0x208 B.
- **Przygotowanie [V]:** dla każdego z dwóch statków: obiekt = `a2[halfword ship+0]`; `func_80019808(obiekt+0x30, pos(+0x44/48/4C))` (translacja) i `func_800199B0(obiekt+0x30, kąty +0x74/76/78)` (obrót) – ustawia macierz modelu na pozycję/orientację statku. Dla statku A pobiera 4 punkty `func_8001ECBC(buf, model, a2[0x78], i)`, i = 0..3 (do `sp+0x58/68/78/88`; [I] = cztery narożniki obrysu kolizyjnego statku), a następnie 8× `func_8001CE80` (łączenie punktów w krawędzie/ściany, wyniki do `sp+0xD8…0x128`; semantyka [?]).
- **Dane kolizyjne toru [V]:** `a2+0x78` → struktura z licznikiem `halfword +0x20` i wskaźnikiem listy `+0x24`; pętla po rekordach o **typach 1, 2, 5, 6** z różną długością rekordu (**0x10, 0x1C, 0x18, 0x24 B**; typ w `halfword +0`), każdy ładuje trzy punkty `func_8001ECBC` (`sp+0x28/38/48`); **inny typ → wywołanie `func_80008C40` z numerem linii 0x17D (381)** (obsługa błędu/asercji, `ErrorHang`-podobna) [V]. Potem skok przez tablicę `0x80001278` (6 pozycji; `s4 < 6`) do testów (`func_8001CF88` ×7, `func_8001CDE8`, `func_8001CC94` ×3) [V].
- **Reszta funkcji (od 0x80024568) nieprzeczytana [?]**; wynik zwracany i wpływ na `+0xB0/+0x10`, prędkość, obrażenia [?]. Brak testu [N].

### Uzupełnienie: `func_80023FEC` – koniec (0x80024568–0x800248D0) [V]

- Wynik: **zwraca 1** (`v0 = 1` @0x80024874, skok do epilogu) gdy dla jakiejś ściany/rekordu suma trzech wywołań `func_8001CC94` (`s0 = r1 + r2 + r3`) jest **≥ 0x7530 (30000)** (`slti s0,s0,0x7530` – gdy mniejsze, pętla przechodzi do następnego z 6 testów `s4 < 6`, a po wyczerpaniu rekordów wynik **0**, `v0 = 0` @0x800248A0) [V].
- Pętla wewnętrzna (6 przebiegów × rekord): `func_8001CF88` ×(4 gałęzie przez tablicę `0x80001278`) → wektory `sp+0x138/0x148`; `func_8001CE80` (wynik do `sp+0xA8…`); `func_8001CDA0` ×2 (jeden wynik jest dzielnikiem: `div (s0 = w<<12) / v0`, przy dzielniku 0 → pominięcie rekordu `beql v0,zero`); arytmetyka stałoprzecinkowa **12-bitowa** (`mult … sra 12`, wartość `a0 ≤ 0x1000` = „≤ 1.0” jako warunek, że punkt leży w granicach – typowy test przynależności współrzędnych barycentrycznych) [V mnemoniki; I interpretacja].
- [I] Funkcja `bool ShipHullOverlap(idxA, idxB, models, ships)`: dopasowuje obrys dwóch statków (4 narożniki + rekordy typów 1/2/5/6) i zwraca 1 przy przecięciu; próg 30000 to suma „głębokości”/odległości [?]. Nie sprawdzono, kto ją wywołuje i co dalej robi z wynikiem (kolizja statek–statek? doc 22/16) [?]. Brak testu [N].

### Uzupełnienie: powiązanie `func_80023FEC` ↔ `func_80023838` [V]

Wołającą `func_80023FEC` jest `func_80023838` (opisana wyżej w tym dokumencie: „kolizje statek–statek”, początek, reakcja i efekty): wywołanie `func_80023FEC(a0 = B, a1 = A, a2 = modele, a3 = tablica statków)` po wstępnym teście odległości `|ΔPos>>3| < 0x78`; tylko wynik **1** uruchamia dalszą reakcję (masy, prędkość środka masy, odbicie 0,5, rozsunięcie). Zatem **`func_80023FEC` = test dokładnego przecięcia obrysów statków (narrow phase)**, a próg 30000 w jej końcówce rozstrzyga o trafieniu [V kod; I nazwa]. (Notatka procesowa: przed dopisaniem tego wpisu nie sprawdziłem doc 58 pod hasłem `80023838` i omal nie powtórzyłem opisu – doc 58 już go zawiera.)

### Uzupełnienie: sens progu 30000 w `func_80023FEC` [V fakty / I wniosek – rozstrzyga wcześniejsze „[?]”]

Fakty [V]: `func_8001CC94(a,b)` = **kąt między wektorami** (jednostka: π = 0x4000 = 16384, zob. `func_8001CF18` wyżej); w `func_80023FEC` trzy kolejne wywołania `func_8001CC94` sumują się do `s0` i porównanie `s0 ≥ 0x7530 (30000)` daje wynik 1. Pełny kąt 2π = 0x8000 = **32768**.
Wniosek [I, silny]: to klasyczny **test „punkt wewnątrz trójkąta/wielokąta” metodą sumy kątów** – dla punktu leżącego wewnątrz suma kątów między wektorami do kolejnych wierzchołków wynosi 2π (32768); próg 30000 (≈ 91,6 % pełnego kąta) to tolerancja numeryczna. Punkt = jeden z narożników obrysu jednego statku (`func_8001ECBC`), trójkąt = ściana (rekord typów 1/2/5/6) drugiego statku, wektory budowane przez `func_8001CE80` (6 prób `s4 < 6`: kombinacje punkt × ściana) [I]. Wcześniejsze „[?] – suma głębokości” było błędne; poprawka. Nie sprawdzono w grze [N].

### Uzupełnienie: podfunkcje testu kolizji statków [V kod / I interpretacja]

- **`func_8001CE80(a0,a1,a2,a3; stos: b0,b1,b2,b3; out=sp+0x20)`** [V, 17 instr.]: dwa wektory 4-słowowe przekazywane po wartości; `out[0] = b0 − a0`, `out[1] = b1 − a1`, `out[2] = b2 − a2` (czwarte słowo ignorowane). To **różnica wektorów `b − a`** (wektor od punktu `a` do `b`) [V]. W `func_80023FEC` użyta do budowy krawędzi/wektorów z punktów obrysu.
- **`func_8001CF88(out, x, y, z)`** [V, 9 instr.]: `out = (x, y, z)` (zapis trzech słów) – ustawienie wektora (odpowiednik `VecSet3`, doc 75).
- **`func_8001CDE8`** = iloczyn wektorowy `>>9` (doc 75, już opisane) [V].
- **`func_8001ECBC(out, model, hull, idx)`** [V przebieg / I sens]: zapamiętuje translację (`+0x14/18/1C`) dwóch globalnych macierzy (`*(0x800CBAF0)` i `*(0x800AB228)`, `lui 0x800D −0x4510`, `lui 0x800B −0x4DD8`) na stosie, zeruje je (`func_80019808(..,0,0,0)`, `func_80019820(..,0,0,0)`), dokłada macierz modelu `func_80019F54(model+0x30)`, bierze wierzchołek `hull+0x14 → [idx·8]` (rekord 8 B) i przekształca go `func_80014FE4(wierzchołek, out)` aktualną macierzą globalną, na końcu **przywraca translacje** [V]. [I] Zwraca więc **pozycję wierzchołka obrysu o numerze `idx` w układzie świata** (obrót + położenie statku `model`), bez trwałej zmiany globalnych macierzy. Użyta 7× w `func_80023FEC` (4 narożniki + 3 punkty ściany). Brak testu [N].

### Uzupełnienie: `func_80024BF4` – ogon (0x80025600–0x80025F28) [V przegląd struktury; szczegóły reakcji [?]]

- **Pętla zewnętrzna** [V]: indeks rekordu `sp+0xA8` rośnie o 1 (`rekord += 0x14`), dopóki `< (s16)(*(ship+8)+0x90)` (liczba rekordów ścian sekcji); rekordy z `byte +0xF & 1` są pomijane/oznaczają koniec grupy (0x80025600, 0x80025668–0x80025698).
- **Wejście do gałęzi z czyszczeniem flagi** (0x8002562C–0x80025660) [V]: `ship+0x10 &= ~0x20` (zdjęcie bitu „strona toru”), `rekord = *(0x8008A98C /*lui 0x8009 −0x5674*/ +0x1C) + 20·(s16)(*(ship+8)+0x8E)` – pierwszy rekord sekcji statku, po czym szuka rekordu z `+0xF & 1`.
- **Schemat testu ściany** [V, powtarza się ~6×]: `func_8001812C(rekord, 0, 0, &p)` (wierzchołek) → `func_80026C00(p, krawędź…)` (odległość od płaszczyzny; `> 0` → skok na następny rekord 0x80025C24); gdy `*(*(ship+8)+0x96) & 0x10`/`& 0x8` – warianty z `func_80026CD0` (rzut punktu przy zderzeniu, tryb 1/0 wg flagi) – jeden z dwóch zestawów ścian (lewa/prawa) wg bitów 0x10 / 0x8 sekcji; po trafieniu `func_8002682C` (0x80025C18, twarde uderzenie, doc wyżej) lub – przy innym warunku (`& 0x18`) – `func_80026060` / `func_800263EC` (łagodniejsze, 0x80025D30–0x80025EB8) [V wywołania; kryteria wyboru w pełni [?]].
- **Koniec** [V]: jeżeli `halfword 0x80091CA0 ≠ 0` (`lui 0x8009 +0x1CA0`; wartość startowa/zapisy – wg doc 03 brak zapisów, tylko ten odczyt [?]), wywołuje `func_80025F30(ship)` (hamowanie/wypchnięcie, opisana wyżej) [V]. Brak testu [N].

### Uzupełnienie: `halfword 0x80091CA0` [V]

Wartość początkowa w ROM (`rom = 0x88910 + (0x80091CA0 − 0x80087D10) = 0x928A0`) = **0** [V]. Skan wszystkich funkcji po wzorcu `…, 0x1CA0(reg)` znalazł **tylko jeden odczyt** (`func_80024BF4` @0x80025EE8) i **zero zapisów** w tej postaci [V]; zapis innymi kombinacjami adresu (np. przez rejestr bazowy z innym `lui`) nie wykluczony [?]. Wniosek [I]: w niezmodyfikowanej grze `func_80025F30` **nie jest wywoływana** z końca `func_80024BF4` (warunek `≠ 0` nigdy nie spełniony); to martwa/debugowa ścieżka. `func_80025F30` ma więc tu znaczenie tylko jeśli ktoś ustawi zmienną (cheat/hak) [I]. Brak testu [N].

### Uzupełnienie: `func_8002D350` – mapa funkcji (HUD wyścigu, 3489 instr.) [V liczby i adresy wywołań; I sens]

Funkcja jest wołana z `RaceRender` (doc 11/26; w call-grafie jedyny wołający `func_80034D64`, doc 04) i rysuje HUD; jej cała treść nie została przeczytana [?]. Zebrano mapę wywołań [V]:
- **Histogram wywołań:** `func_80035C98` (DrawText) ×45, `func_8002B1E0` ×10, `func_8002C018` (itoa) ×7, `func_8002B91C` ×7, `func_8007DBD4` ×5, `func_8002B9E4` (DrawTextBox) ×5, `func_80030D78` ×4, `func_8002CB40` (DrawTextShadow) ×4, `func_80035F1C` (DrawTextSmall) ×3, po 1–2: `func_8006EE20` ×2, `func_80030A1C` ×2, `func_8002C080` ×2, `func_8002BCE8` ×2, `func_8003575C` ×2, pojedyncze: `func_8006EF2C`, `func_8006EF10`, `func_8006EA10`, `func_8006AFF0`, `func_8005BFE8`, `func_8005BFD4`, `func_80049E20`, `func_800361B4`, `func_80035B30`, `func_800339C0`, `func_8002AA38`.
- **Rozmieszczenie (adresy wywołań):** 0x8002DC9C/DCC4 (`8005BFE8/BFD4`) → 0x8002E11C (`800339C0` HUD checkpointów, doc 11) → 0x8002E3B8–0x8002E4BC (`8006EE20` ×2, `8006EA10`, `8006AFF0`) → **0x8002E98C/EAA8 (`func_80030A1C` = miejsce gracza; zapisy `0x800AA0C0…`, `ship+0xFC` @0x8002EA64, doc 24/58)** → 0x8002ECFC–0x8002F43C (`8007DBD4` ×4) → 0x8002FE78 (`80035B30`) → **0x800305B8–0x800306C0 (`func_80030D78` ×4 = czasy okrążeń gracza 1–4, doc 75)** → 0x800307BC (`func_80049E20` = zatrzymanie wibracji) → 0x8003082C (`8002AA38`) → 0x800308E8–0x80030994 (`8006EF10/EF2C`, `8007DBD4`, `800361B4`).
- [I] Kolejność: najpierw elementy HUD podczas wyścigu, potem blok „wyniki/koniec” (miejsce, czasy, stop wibracji). `func_80049E20` w tym miejscu potwierdza, że wibracje są zatrzymywane przy wyświetleniu wyników. Szczegóły rysowania (45× DrawText) nieprzeczytane [?]. Brak testu [N].

### Uzupełnienie: `func_8002D350` blok 0x8002E380–0x8002E4D0 – śledzenie czasów okrążeń gracza 1 [V asembler / I znaczenie]

Dla statku gracza 1 (`word 0x800A5E2C`; `sp+0x290` = baza tablicy statków) [V]:
- `lap = (s8) ship+0xCA`; blok wykonuje się, gdy `lap ≥ 2` (inaczej skok do 0x8002E430) [V].
- `w = word[ship + 4·lap + 0xC8]` – element tablicy słów od `ship+0xC8` indeksowany tym bajtem [V] (zgodne z tablicą czasów okrążeń od `+0xD0`, notatka w podsumowaniu: lap=2 → `+0xD0`; dokładne znaczenie indeksu `0xCA` [?]).
- Gdy `word 0x80091CC0 == 0` (nie ustawione): `word 0x80091CC4 = w`, wywołanie `func_8006EE20(sp+0x2A0, sp+0x2A4)`, `word 0x80091CC0 = s0` (rejestr `s0`, wartość zapewne 1 – „ustawione”) [V adresy; I: pierwsza rejestracja czasu referencyjnego].
- W przeciwnym razie, gdy `w < word 0x80091CC0`: `word 0x80091CC4 = w` + `func_8006EE20(…)` [V] (uwaga: porównanie jest z `0x80091CC0`, a nie z `…CC4`; nazwy zmiennych [?]).
- Po obu gałęziach: `word 0x80091CCC = word[ship+4·lap+0xC8] − word 0x80091CC0` [V] – różnica bieżącego czasu i wartości `…CC0` (zmienna odczytywana przez `func_800339C0`, doc 11/03) [V].
- Następnie `func_8006EA10(word 0x800AA068 (…−0x5F98+4), word −0x5F98, 1)` i dla `g_gameType ≠ 3` oraz `idx_pętli == gracz 1`: gdy `lap ≥ 2` i `lap ≤ byte[0x80091DE0 + (s8)(*(sp+0x2A0)+8)] + 1` → `func_8006AFF0(sp+0x2A0, sp+0x2A4, sp+0x290, 1)` [V].
- [I, słabe] Wygląda na **śledzenie rekordowego/porównawczego czasu okrążenia** (zmienna `0x80091CC0/CC4`) i wyświetlanie różnicy (`…CCC`); `func_8006EE20` i `func_8006AFF0` prawdopodobnie zapis/prezentacja rekordu [?]. Nie przeczytano tych funkcji; brak testu [N].

### Uzupełnienie: `func_8006AFF0` i `func_8006EE20` – rekordy czasów [V kod / I znaczenie; docs 10 i 14 wspominają ekrany „NEW LAP/RACE RECORD”]

**`func_8006AFF0(rek, buf, ships, idx, tryb)`** (`rek` = struktura wyścigu: `+4` klasa (byte), `+8` tor (s8); `buf` = bufor wyniku; `tryb` = ostatni bajt piątego argumentu `sp+0x33`) [V przebieg]:
- Klasa efektywna `t1 = rek+4` (+8 gdy `g_gameType == 1` lub (`== 6` i `0x800C5B35 == 2`)) [V].
- **Tabela rekordów** [I]: adres rekordu = `0x800EFED0 + 28·tor + 112·t1` (`lui 0x800F −0x130`; `+0x4` = rekord czasu wyścigu, `+0x10` = rekord okrążenia; rozmiar 28 B/tor, 112 B/klasę) – liczba klas i torów w tabeli [?].
- **tryb == 1 (okrążenie)** [V]: jeśli czas okrążenia gracza `word[ship+0xC8+4·lap]` (lap = `byte ship+0xCA`, lub lap == 2) **< rekord `+0x10`** (oraz lepszy niż już zapisany w `buf+0x3C`): `buf+0x3C = czas`, `buf+0x40 = byte 0x800A5E2F` (zapewne numer statku/zespołu gracza [?]), `word 0x800AA05C` (`lui 0x800B −0x5FA4`) = czas, `buf+0x48 |= 1` i `buf+0x49 = buf+0x48` (flaga „nowy rekord okrążenia”); potem, jeśli `lap ≤ byte[0x80091DE0 + tor] + 1` → `PlaySfx(0x3B, 0x1FE, 0xF, 0xF, 0x100)` (dźwięk rekordu) – z wyjątkiem trybu 6 z `+0x5B35 == 2` [V].
- **tryb ≠ 1 (cały wyścig)** [V]: sumuje czasy okrążeń (`0x800A10C8 + 16·i`, i < `byte 0x80091DE0[tor]`) do `buf+0x20`; jeśli suma **< rekord `+0x4`**: `buf+0x30 = suma`, `buf+0x34 = byte 0x800A5E2F`, `buf+0x44 = word ship+0xF0`, `buf+0x48 |= 2` (flaga „nowy rekord wyścigu”), zapis sumy do `word 0x800AA0DC` (`lui 0x800B −0x5F24`) [V].
- [I] Funkcja **sprawdza i oznacza nowy rekord** (flagi `buf+0x48/0x49` bit 1 = okrążenie, bit 2 = wyścig) i odtwarza dźwięk – nie zapisuje samej tabeli rekordów (zapis do `0x800EFED0` nie znaleziony w tej funkcji [?]).

**`func_8006EE20(a0, a1)`** [V]: gdy `halfword 0x800A1118+0xE == 0`: `word 0x800A517C` (`0x800A1118 + 0x4064`) = `word 0x80091CC4`; kopiuje 6 słów z `0x800A9FF0` (`lui 0x800B −0x6010`) do `0x800A517C+4…` (`0x800A1118+0x4068`); następnie **kopiuje blok 0x4080 (16512) B z `0x800A1118` do `0x800A5E38`** (pętla po 16 B, wariant dla nieporównanych wskaźników `lwl/lwr`) [V]. [I] Migawka stanu (bufor ~16 KB) – możliwie zapis „najlepszego okrążenia”/powtórki (duch?); w doc 13 jest wzmianka o „duchu” dla Stealth, niezwiązana [?]. Brak testu [N].

### Uzupełnienie: tabela `0x800EFED0` = tabela rekordów (domyślne czasy) [V kod / I wniosek; koryguje opis w doc 71]

- `func_8006AD10` (doc 71) buduje w `0x800EFED0` **16 grup × 4 rekordy po 0x1C B** (stride grupy 0x70) [V]: dla grupy `g` (0..15; `g−8` dla `g ≥ 8`, wybór wiersza z trzech tablic 128 B z ROM `0x80003D58/3DD8/3E58`) i rekordu `k` (0..3): `+0x0/+0x9` = napis (`func_8000F12C` = strcpy, nazwa), `+0x4` = wartość z tablicy ×60 (`v·15·4`), `+0x10` = wartość z drugiej tablicy ×60, `+0x14` i `+0x8` = bajt **0xF**, `+0x18` = k [V].
- Ta sama tabela jest odczytywana w `func_8006AFF0` (`0x800EFED0 + 28·tor + 112·t1`, `+0x4` = rekord wyścigu, `+0x10` = rekord okrążenia, wyżej) i w ekranach końca/rekordów (`func_8006B2D0`, `func_8006BA04`, HUD `0x8002DE84`, menu `0x80059A50…`) [V adresy odczytów].
- **Wniosek [I, silny]:** to **tabela rekordów (najlepsze czasy/nazwy)**, a nie „menu zapisu” jak w nagłówku doc 71; marker `0x25345327` na `+0` struktury wejściowej oznacza „tabela już zainicjowana (wczytana)”. Autor wpisu w doc 71 uzasadnia „menu zapisu” z samego markera; faktyczne użycie to rekordy [I]. Czy tabela jest zapisywana na Controller Pak / do pliku – nie sprawdzono [?]. Brak testu [N].

### Uzupełnienie: domyślne rekordy z ROM i KOREKTA ról `rek+4` / `rek+8` w `func_8006AFF0` [V dane ROM]

Dane z ROM (tablice `0x80003D58` = nazwy (4 B ASCII), `0x80003DD8` = wartość „wyścig” (s), `0x80003E58` = wartość „okrążenie” (s); `rom = 0x1000 + (vram − 0x80000400)`) [V]; 8 grup po 4 wpisy (grupa = tor 0..7; druga połowa grup 8..15 kopiuje te same dane – wariant), wpis `k` = (nazwa, wyścig s, okrążenie s):
0: DIG 102/50, JEF 131/43, MRK 127/31, DAN 137/26 · 1: JAN 141/70, JON 193/63, „D D” 188/46, BEN 206/40 · 2: ASH 156/77, STE 209/69, HOS 197/48, NEV 216/42 · 3: ROB 108/53, AJS 147/48, TOM 147/36, SEB 162/31 · 4: ONE 147/72, ARM 200/66, LAS 199/49, ROB 224/44 · 5: HAR 139/68, „RY” 185/61, ART 186/45, HUR 213/42 · 6: „S H” 113/55, ARS 161/53, MSP 158/39, „CW” 171/33 · 7: (puste), (puste), POL 192/47, CJR 220/43. (Nazwy w ROM są tylko trzyliterowymi inicjałami; „RY”, „CW” itp. to wpisy krótsze niż 3 znaki.)
**Liczba okrążeń wg klasy prędkości [V]:** `byte[0x80091DE0 + klasa]` = **2, 3, 4, 5** dla klas 0..3 (ROM, `0x80091DE0` = rom `0x929E0`, bajty `2,3,4,5,255,255,…`); stąd stosunek czasu wyścigu do okrążenia w wpisach k=0..3 ≈ 2, 3, 4, 5 okrążeń (np. 131/43 ≈ 3, 137/26 ≈ 5) [I zgodne].
**Korekta [V]:** w `func_8006AFF0` adres rekordu = `0x800EFED0 + 0x70·(rek+4 [+8 w wariancie]) + 0x1C·(s8 rek+8)`, a `byte[0x80091DE0 + (s8 rek+8)]` = liczba okrążeń, więc **`rek+8` = klasa prędkości (wpis k = 0..3)**, a **`rek+4` = indeks toru (grupa 0..7, +8 wariant)** – odwrotnie niż napisano w dodatku o `func_8006AFF0` powyżej (tam: „`rek+4` klasa, `rek+8` tor” – błąd, poprawiony tutaj). Brak testu [N].

### Uzupełnienie: nazwy funkcji, które oznaczono jako [?] [V wg docs 04/75]

- `func_8004F660` = **RenderListReset/Init** (doc 04 l.525; doc 75: zeruje `n` wpisów po 12 B, ustawia wskaźnik na dane obiektu z tablicy modeli), `func_8004F790` = **RenderListFlush** (przechodzi kubełki materiałów i emituje polecenia do bufora DL), `func_8004FA30` = **RenderListAdd** (dodaje pozycję do kubełków z puli węzłów 12 B) [V: opisy w docs 04/75]. Zatem wzorzec w `func_800286D0` (`func_8004F790(0x800C44C0, s3)` na końcu) = **spłukanie listy renderowania po dodaniu obiektów** (zamyka punkt „[?] begin/end bufora rysowania” z początku doc 58) [I zgodne].
- `func_8007DBD4` = **Sprintf** (doc 04 l.1050: `sprintf(buf, fmt, …)` przez `func_8007E2A0`); wołana 5× z `func_8002D350` do formatowania napisów HUD (np. czasy) [V nazwa; I użycie]. Do uzupełnienia wcześniejszego histogramu `func_8002D350`.

### Uzupełnienie: zapisy do `word 0x800AA038` [V skan `sw …,-0x5FC8(reg)` (bazy `lui 0x800B` sprawdzone dla wszystkich 14); znaczenie wartości – PATRZ KOREKTA niżej]

Skan wszystkich funkcji: 14 zapisów [V]: `0x8006CAA4` (**0**, razem z `halfword 0x8008A986 = 0` – reset/inicjalizacja), `0x8006CDA4` (**1**, w `func_8006CD1C`: koniec wyścigu, `g_gameType = 99`), `0x8006CF3C` i `0x8006CF84` (**2**, w `func_8006CDB0`, razem z `halfword 0x8008A986 = 3` i `g_gameType = 99`), `0x8006D5E8` (**1**), `0x8006DADC` (**2**, `0x8006DABC` ustawia też `g_gameType = 99`), `0x8006DAF8` (z `a3`), `0x8006DCC0` (**2**, tuż po `func_800518C0`), `0x8006E6AC` (`s0`), `0x8006E6E0` (`v1`, razem z bajtem menu `+0xC = 0x63`), `0x8006E718` (`a3`), `0x8006E788` (`a1`) – wszystkie w obsłudze menu pauzy/końca w `funcs_11` – oraz 2 zapisy w `func_8004A660` (RaceUpdate; leży w pliku `funcs_6.c`): `0x8004AF84` (**2**) i `0x8004B050` (`a1−1`) [V].
Odczyty znane: `func_8006C130` (warunek `== 0` dla ustawienia `0x800A5E28`), `func_8006CD1C`, `RaceUpdate` (doc 58 wyżej).
[Stary wniosek „0 = wyścig trwa, 1 = koniec, 2 = wyjście” jest **nieaktualny** – patrz sekcja KOREKTA niżej: to licznik klatek do wyjścia z wyścigu.]

### KOREKTA: `0x800AA038` i `0x800A5E28` to liczniki odliczane w `func_8004A660` (RaceUpdate) [V kod 0x8004AF10–0x8004B070]

- **Zapisy w `funcs_6` z poprzedniego wpisu to ta sama funkcja** [V]: `0x8004AF84` i `0x8004B050` leżą w `func_8004A660` (RaceUpdate, 1277 instr.), nie w „innym module”.
- **`word 0x800A5E28`** [V]: jeśli `> 0`, to co klatkę jest **zmniejszane o 1** (0x8004AF3C–AF40). Gdy `word 0x800AA088 == 1` (to NIE `g_gameType`; `0x800AA088` = flaga z doc 33/03, ustawiana tylko w kodzie menu; początek RaceUpdate 0x8004A6AC przy tej fladze =1 ustawia też wpisy `0x800A9EC0..CC = −1`), wołane jest `func_8006CD1C(0x800A9F00)`; jeśli zwróci 0, a licznik `0x800A5E28` jest już `== 0`, ustawiane jest **`0x800AA038 = 2`** (0x8004AF84). Zatem `0x800A5E28` to **licznik opóźnienia po ukończeniu przez wszystkich** (wartość początkowa ustawiana w `func_8006C130`/`func_8006E880`; opis „flaga” z doc 03/58 był uproszczeniem [korekta]; konkretną wartość początkową ustawia `func_8006E880` [?, nie sprawdzone tu]).
- **`word 0x800AA038`** [V]: w tej samej funkcji (0x8004B02C–B060): jeśli `> 0` i `word 0x8008A9CC == 0` → **odejmowane 1 co klatkę**; gdy po odjęciu wynosi `0` → **`func_8006CC4C()`** (wyjście z wyścigu, zapis stanu gry, doc 03: `g_gameState`/`g_frontendLoaded`) i RaceUpdate kończy się wynikiem 0 (0x8004B068). Czyli `0x800AA038` = **licznik klatek do opuszczenia wyścigu**, a wartości 1/2 z `func_8006CD1C`/`CDB0` oznaczają **odliczanie 1 lub 2 klatek** [V mechanizm; I: krótki zwłok na wygaszenie ekranu]. Wcześniejszy opis „0/1/2 = stan wyścigu” z doc 58 jest **nieprecyzyjny** – wartości przyjmują też inne liczby (zapisy z rejestrów `a3/a1/s0` w `func_8006E1B0`) [?].
- **`word 0x8008A9CC`** [V odczyt]: gdy `≠ 0` licznik `0x800AA038` stoi, a przy `0x8004AF8C` (`== 0` → pomija) jest warunkiem wywołania `func_8006CDB0` (obsługa menu pauzy/końca) – zapewne **flaga pauzy/menu aktywnego** [I; doc 03 podaje tylko „dane mikrokodów RSP” – nazwa błędna z powodu nakładania sekcji]. Brak testu [N].
- Pętla 0x8004AE90–AF0C [V]: dla `i < numPlayers` czyta słowo `0x800AA010 + 4i` (tablica blokad broni gracza, doc 33) i **tylko gdy ≠ 0** woła `func_8006CDB0` (a0 = bufor na stosie, a1 = `0x800AA068`, a2 = `0x800A9F00`, a3 = `0x8008A998`, na stosie m.in. `0x8009BC90`, `0x800A9F70`, indeks `i`); wynik zapisuje do `word 0x80096A4C` (wskaźnik listy wyświetlania [I]); gdy wywołanie zwróci bez zmiany, `byte 0xCB0($sp)` zerowane. Znaczenie lock≠0 jako warunku obsługi menu [?].

### func_8004A660 (RaceUpdate) – blok kamer 0x8004B0A0–0x8004B1F8 [V kod; I znaczenie] (wskaźniki handlerów kamer były już w docs 01 i 03; tu dodane: argumenty wywołań i tablica eliminacji)

- Po odliczaniu `0x800AA038` (patrz wyżej) RaceUpdate ustawia `byte 0x8009225C = 1` i wywołuje **handlery kamer przez wskaźniki funkcji**, osobny dla każdego gracza [V]: P1 = wskaźnik z `word 0x800A1044`, P2 = `0x800A5E18`, P3 = `0x800A5E1C`, P4 = `0x800A5E20` (P2–P4 ustawia `func_8006C130`, doc 58 wyżej: `0x8001B7C4` / `0x8001B968`; zawartość `0x800A1044` nie sprawdzona [?]). P2 tylko gdy `numPlayers ≥ 2`, P3 gdy `≥ 3`, P4 gdy `≥ 4` (`byte 0x800C5B30`).
- Argumenty [V]: `a0 = 0x800CBAF0 + {0, 0x1C, 0x38, 0x54}` (struktury po 0x1C B – te same globale `0x800CBAF0` co w `func_8001ECBC`), `a1 = adres statku gracza` = `word[0x800AA0A4] + idx·0x108` (idx: P1 `0x800A5E2C`, P2–P4 `0x800A9F8C/90/94`), `a2 = 0x8009BD30 + {0, 0x4C, 0x98, 0xE4}` (bufory po 0x4C B; w pierwszej wersji wpisu błędnie 0x800ABD30 – poprawione po przeliczeniu `lui 0x800A −0x42D0`) [V arytmetyka lui/addiu].
- 0x8004B1A4–0x8004B2xx: dla P1 i P2 (potem analogicznie dalej): jeśli `word[0x800A9EC0 + 4·idx] == 6` (tablica eliminacji, doc 57; 6 = eliminacja w wielu graczach) → `ship+0x10 &= ~4` (zdejmuje bit 0x4 flag statku) [V]. Znaczenie bitu 0x4 w `+0x10` [?].

### func_8004A660 – pętla po statkach 0x8004B2A4–0x8004B3C8: dryf wyeliminowanego statku [V kod; I znaczenie]

- Pętla po 15 statkach (`s4` = indeks, `s5` = offset `idx·0x108`, `s6` = wskaźnik na wpis tablicy eliminacji `word[0x800A9EC0 + 4·idx]`, doc 57) [V]. Statek z `+0xB0 & 0x8000` jest pomijany; wpis `≤ 0` → pominięcie całego ciała (0x8004B9E8).
- Ruch wykonuje się tylko dla **statku jednego z graczy** (indeks = `0x800A5E2C` / `0x800A9F8C/90/94`) **z wpisem eliminacji `≥ 0x10`**; statki sterowane przez AI nie wchodzą w ten blok (skok 0x8004B3C8) [V].
- Wykonywane [V]: `pos(+0x44/48/4C) += vel(+0x54/58/5C) >> 6`; następnie `vel −= vel >> 3` (tłumienie o 1/8 na klatkę) dla wszystkich trzech osi; `halfword +0x78 += (vel_x + vel_z) >> 5`; `halfword +0x7A = 0`.
- [I] To **dryf/obrót wyeliminowanego statku gracza** po zainicjowaniu licznika eliminacji (pierwsze klatki, gdy licznik `≥ 0x10`; licznik startuje od `0x3C`/6, doc 57 – przy 6 w multi warunek `≥ 0x10` nigdy nie zachodzi [I z doc 57]). Konsekwencja [I]: ten dryf dotyczy trybu jednego gracza. Brak testu [N]. `+0x78` to kąt (doc 58: `+0x74/76/78`), więc statek się obraca zależnie od prędkości [I].

### func_8004A660 – 0x8004B3CC–0x8004B6F8: efekty eksplozji wyeliminowanego statku (wpis eliminacji `v < 0xF`) [V kod; I znaczenie]

- Warunek [V]: `v = word[0x800A9EC0 + 4·idx] < 0xF` (dla `v` ≤ 0 pominięte wcześniej). `s3 = (0xF − v) << 6` (rozrzut rośnie wraz z odliczaniem w dół), `s2 = s3 / 2`.
- Zależnie od licznika `v` [V]: gdy `v & 7 == 7` (co 8 klatek), gdy `v mod 6 == 4` i `v mod 6 == 1` (mnożenie przez `0x2AAAAAAB` = dzielenie przez 6) wołany jest generator efektu: `func_800683D8(x, y, z, −1)` (dla `v & 7 == 7`) i `func_80068590(x, y, z, −1)` (dla `v mod 6 == 4`), a trzecia gałąź (od 0x8004B5D8, `s3 = (0x14 − v) << 6`, `v mod 6 == 1`) – kolejny efekt [V początek; reszta do 0x8004B6F8 nieczytana [?]].
- Pozycja efektu [V]: `x = ship+0x44 + (Rand() mod s3) − s2`, `z = ship+0x4C + (Rand() mod s3) − s2`, `y = ship+0x48 − (Rand() mod 127 w przybliżeniu: wyrażenie z 0x81020409 = dzielenie przez 127)` – losowe rozrzucenie wokół statku, `func_8001CFAC` (wołana 3× na efekt; w doc 04 bez nazwy: 9 instr., czyta i zapisuje `0x8008A978`) – [I] generator liczb losowych, algorytmu nie sprawdziłem [?].
- [I] To **seria wybuchów/dymu wokół statku gracza, gdy licznik eliminacji spada poniżej 15**; nazwy `func_800683D8`/`func_80068590` nie nadane [?]. Brak testu [N].
