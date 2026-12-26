# 40. Rockets (typ 1) – start `func_8003BC14` i lot `func_80041B90`

Legenda: [V] = asembler (0x8003BC14–0x8003BEA8, 0x80041B90–0x80042614+), [I] = wniosek, [?] = nieustalone. Spawn: doc 36 (typ 1: handler `8003BC14`, `+0x42 = 1`, `ship+0xBE = 0`, PlaySfx(0x20,0xA0)).

## Start – `func_8003BC14` [V]
- Ta sama konstrukcja co doc 38: właściciel-gracz → od razu start (`życie = 0xC8` = 200), AI → najpierw odliczanie od 0x28 (40 kroków) i dopiero start.
- Zajęcie slotu: pętla `i = 0..11` po tabeli slotów `D_800A9EB8 + 8·i` (pole `s16 +4`: 0 = wolny); brak wolnego → `życie = 0` (rakieta nie powstaje). `encja+4 = i`. Sloty 0–11 są więc **zarezerwowane dla Rockets** (Missiles: 32–35, doc 38).
- Start jak w doc 38: pozycja/prędkość/kąty strzelającego (`encja+0x1C/20/24 = prędkość z `func_8004069C`), obiekt graficzny `func_800199B0`, `encja+0x44 = 0x80041B90` (lot).

## Lot – `func_80041B90` (2748 B) [V]
1. Cała fizyka i trafienia tylko gdy `D_8008A9D0 ≠ 0` (0x80041BD0).
2. Ruch: prędkość `v` zachowana z poprzedniego kroku, **tłumienie `v −= v>>5`** (×31/32) na każdej osi; pozycja += `v`; sekcja toru `func_8001CA78`; wysokość `encja+0x30 = wysokość toru − 0x12C` (rakieta leci po terenie); `życie −= 1`; przy życiu 0 slot zwolniony (`slot+4 = 0`).
3. Grafika: `func_80019808`, `func_800199B0`, `func_80019E2C`, `func_8004FA30` (lista renderowania), `D_800A0F34 += 1`.
4. **Trafienia** (pętla po 15 statkach): pomijani wyeliminowani (`ship+0xB0 & 0x8000`), reguły właściciela/drużyny jak w doc 39, test **`func_8001CEC4(Δ>>2) < 0x64`** (u rakiet Δ jest przesunięte o 2 bity, u pocisków namierzających o 3 – inne skale; sens wynika z jednostek, nie zmieniam [?]). Statek z `ship+0x10 & 0x4000` → bezpośrednio `func_80042764(1, …)` (typ obrażeń 1); statek ze Stealthem (`ship+0xB0 & 0x100`) pomijany; w pozostałych przypadkach: spowolnienie statku (prędkość −25%, `ship+0x98 >>= 5` w jednej gałęzi), RNG `func_8001CFAC` do jitteru `ship+0x7E/0x80`, **wibracja** dla właściciela/graczy (`80049738(8,port)`, `80049720(0x14,port)`), `func_80042764(1, …)`; potem `życie = −1`, `encja+0x40 = trafiony statek`, slot zwolniony, `PlaySfx(0xA, 0xFF)`.
5. Kolizja ze ścianą toru (`func_80026C00`, jak doc 39): życie −2, slot zwolniony, `PlaySfx(0xB, 0xA0)`.

## 60 FPS – analiza [V logika / I wnioski]
- Stan rakiety (pozycja, prędkość, życie, slot) w tablicach cofanych na klatce pomijanej → **raz na krok 30 Hz** [I]. 
- Skutki niecofane na klatce pomijanej: wibracja, `PlaySfx(0xA,0xFF)` (klucz 0xFF), RNG; obrażenia blokuje hak. Podwójna wibracja/dźwięk możliwe (kosmetyczne).
- Test trafienia na klatce aktualizacji względem pozycji statków cofniętych o pół kroku (doc 35 §1) – jak w doc 39.
## Werdykt Rockets: **OK funkcjonalnie; ryzyko niskie** (kosmetyczne podwojenie; promień trafienia ± pół kroku ruchu statku) [I].

## Nieustalone [?]
Typy 10/11 (`8003C7B8`, `8003CBA0`, pomocnicze, dostają życie 1, tworzone przez `func_800372B8` – nie czytane), seria 3 rakiet (jak tworzone przy jednym strzale), pełna gałąź `ship+0x98 >>= 5`.
