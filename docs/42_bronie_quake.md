# 42. Quake (typ 12) – start i lot fali

Legenda: [V] = asembler (`func_8003AD60`, `func_8003833C`), [I] = wniosek, [?] = nieustalone.

## Start – `func_8003AD60` [V]
- Gracz (właściciel = jeden z 4 slotów graczy `0x800A5E2C`, `0x800A9F8C/90/94`) – życie od razu 0x46 (70). AI: czeka, aż życie spadnie poniżej 2 (odliczanie −1 na krok pod `D_8008A9D0`), potem 0x46.
- Kopiuje sektor właściciela (`encja+8`), prędkość statku >>6 do `+0x1C/20/24`, punkt toru do `+0x2C/30/34` (przez `func_8001812C`/`func_8004069C`), `+2 = 0`, handler `+0x44 = 0x8003833C`.

## Lot – `func_8003833C` [V]
- Działa tylko gdy `D_8008A9D0 != 0` (inaczej wyjście na 0x800388A8) → logika raz na krok 30 Hz.
- Przesuwa się po torze (`func_8001CA78`), życie −1 na krok (~70 kroków ≈ 2,3 s).
- Trafia statki znajdujące się w tym samym sektorze (`ship+8 == encja+8`), z wyjątkiem właściciela i wyeliminowanych. Skutki: prędkość statku >>2 (−75%); AI: `ship+0x98 >>= 2`; gracze: wibracja `80049720(8,port)` + `80049738(0xF,port)`; `PlaySfx(0xA,0xFF,0xF,0x100)`; 3× RNG `func_8001CFAC` + cząsteczka `func_800683D8`; **`func_80042764(0xC, …)`** = typ obrażeń 12.
- Pętle `func_80037CBC/DDC/EF8` – efekty graficzne fali (liczba kroków zależna od `+2`).

## 60 FPS [I]
Stan encji i prędkości statków cofany po klatce pomijanej, obrażenia blokowane hakiem (flaga `0x807FF1F0`) → trafienie liczone raz. Niecofane: `PlaySfx`, wibracja, RNG, cząsteczki → podwojone na klatce skip + update (kosmetyka, jak doc 41).
**Werdykt: OK** (ryzyko tylko kosmetyczne).

## Nieustalone [?]
Dokładna wartość obrażeń typu 12 (doc 23/16), wygląd fali (`80037CBC/DDC/EF8` nie czytane do końca).
