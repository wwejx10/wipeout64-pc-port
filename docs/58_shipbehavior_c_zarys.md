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
| 0x80022714–0x8002292C | `+0x74/76/78/7A/7C/7E/80` (kąty), `+0x54..+0x6C` | `func_80019F90` (arctan), `func_80014C30`, `func_8001CF50`, `func_8001812C` | **sterowanie**: wyznaczenie kąta do punktu toru, ograniczenie różnicy do ±0x800, wygładzanie (`>>`) i zapis kątów |
| 0x80022930–0x80022B2C | `+0x10`, `+0x98` | `func_80026C00`, `func_80024B2C`, `func_80022F28`, `func_8001CEC4`, próg `−0x12C` (wysokość nad torem) | pozycja pionowa, uniki (`func_80022F28`) i kolizje |
| 0x80022B30–0x80022D20 | pozycja `+0x44/48/4C`, prędkość, kąty `+0x76/0x7C/0x7A/0x74` | `func_8001EE08`, `func_80014C30`, RNG | ruch w świecie, odbicie od ścian (jitter RNG) |
| 0x80022D24–0x80022E30 | `+0x10`, **`+0x44/48/4C` (pozycja)**, `+0x98`, `+0x9C`, `+0xC4`, `+0xC8` | RNG ×3 | **losowa korekta pozycji/odbicie po kolizji** lub powrót na tor (zapis pozycji z losowym przesunięciem) [?] |
| 0x80022E34–0x80022F28 | `+0x104`, kąty `+0x74/76/78/7A`, `+0xC6` | `func_8001CF6C` ×3, `PlaySfx`, próg `0x63` (99) | przełączenie trybu (zapis wskaźnika `+0x104` i licznika `+0xC6`, jak AutoPilot, doc 48) – zachowanie przy kolizji/wyłączeniu napędu [?] |

## 60 FPS [I]
`ShipBehavior_C` jest wywoływana przez wskaźnik `ship+0x104` z pętli statków w logice (`RaceUpdate`, tylko klatki aktualizacji – hook „SI wyłączona” doc 14 wchodzi na tym adresie). Zapisy dotyczą wyłącznie tablicy statków (cofanej na klatce skip) i obiektów toru; `PlaySfx`/RNG odpalają się raz na krok 30 Hz → **brak ryzyka 60 FPS** w tej części. Zapis pozycji z RNG (0x80022D24) wykonuje się raz na krok; interpolacja midpoint (doc 35) obsługuje skoki (limit teleportu 0x40000).

## Nieustalone [?]
Dokładne wzory sterowania i ciągu AI (stałe, `sra`), znaczenie `+0xF8`, `+0xC4/+0xC8`, warunki wywołania `func_80022F28`; `func_80023588/23674` (wybór celu) – nieczytane.

## Pogłębienie (wybór celu) [V]/[I]
- `func_80023588(a0=baza tablicy statków, a1=indeks statku)` i `func_80023674(a0, a1)` [V]: oba korzystają z tablicy rankingu (wskaźnik `*(0x800AA02C)` [lui 0x800B −0x5FD4], liczba wpisów = `s16 *(0x80095C70)` [lui 0x800A −0x4390]; wpis 4 B, `s16` pod `+2` = indeks statku). Znajdują pozycję statku `a1` w rankingu.
- `23588` idzie **w stronę lidera** (pozycja −1, przy 0 zawinięcie do `count−1`) [V], `23674` **w stronę ostatniego** (pozycja +1, zawinięcie do 0) [V]. Pomijają statki z `ship+0xB0 & 0x81000000 ≠ 0` (zniszczone/nieaktywne) [V]; maks. 15 prób, zwracają indeks statku lub −1 [V].
- [I] Dla broni namierzających i AI: `ship+0xC1` = statek przed/za nami w rankingu (0x80021D84–0x80021E00 zapisuje wynik do `+0xC1`). Dla trybów 2–4 graczy (`0x800C5B30`) cel nie może być graczem z `0x800A9F8C/9F90` (porównania z `lw −0x6074/−0x6070` = indeksy graczy 2/3) [V]; poza tym ranking jest odczytywany tylko w RaceUpdate → bez ryzyka 60 FPS.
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
