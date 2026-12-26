# 46. Shield – korekta adresów i analiza skutków 60 FPS

Legenda: [V] = asembler/skan, [I] = wniosek, [?] = nieustalone.

## Korekta doc 45 [V]
Uchwyt pętli dźwięku osłony leży pod **0x800972F8** (`lui 0x8009` + `0x72F8`), nie 0x800A72F8 (błąd w pierwszej wersji doc 45 – poprawiony). Leży więc w zakresie cofanym po klatce pomijanej (0x80089000–0x80092180/0x800921A0–0x80098000? **0x800972F8 należy do drugiego zakresu 0x800921A0–0x80098000** [V]) – tak samo bajt `0x80091F00`.
Odczyty/zapisy uchwytu: 0x800371BC/E4 (`func_80037…` – start Energy/Quake? [?]), 0x8003ED5C/EDC8 (start pętli w handlerze Shield), 0x8003FCB4/CC (koniec w handlerze Shield), 0x80051A1C, 0x8005DB58/84 (inne funkcje – nie czytane [?]). Bajt `0x80091F00`: zapisy 0x80037200, 0x8003EDE0, 0x8003F0B8, 0x8006CC0C, odczyt/zapis 0x800414B4/D0 (`func_8004…` – logika wyboru broni / „czy gracz ma już Shield”).

## Wnioski o dźwięku [I]
- Start pętli (`func_800700A8`) następuje przy pierwszym uruchomieniu handlera. Entity powstaje w logice statku (`RaceUpdate`, tylko klatki aktualizacji), a handler po raz pierwszy biegnie w `RaceRender` TEJ SAMEJ klatki aktualizacji (nie jest cofany) → uchwyt zostaje zapamiętany poprawnie, brak osieroconego głosu.
- Koniec pętli (`func_8007006C`) może zostać wywołany na klatce skip (stan cofnięty: uchwyt ≠ 0, flaga 1) i ponownie na klatce aktualizacji – podwójne zatrzymanie tego samego głosu. `func_8007006C` zeruje wskaźnik po zatrzymaniu (`sw $zero,0($s0)`), ale po cofnięciu uchwytu drugie zatrzymanie dotyczy już zwolnionego głosu [?] – skutek zależy od `func_80073B1C`; nie zweryfikowano.

## Nowa różnica 60 FPS: błysk osłony po trafieniu [V + I]
- `func_80042764` ustawia liczniki **`0x800AD750 + 4·gracz`** i **`0x800AD700 + 4·gracz`** (lui 0x800B, −0x28B0 / −0x2900) na **0xFF** (typy obrażeń 0x80/0x81 i ścieżka osłony, @0x80042F10–54), a handler Shield (8003EE00–EE5C) **zmniejsza je o 0xA na wywołanie** (pod `D_8008A9D0`) i obcina do 0.
- Te adresy NIE leżą w żadnym cofanym zakresie (`w64_state_ranges`), a handler biegnie w KAŻDYM `RaceRender` (też na klatce skip) → licznik maleje **dwa razy na krok logiki** = błysk/podświetlenie osłony po trafieniu gaśnie **dwa razy szybciej** niż na oryginale (≈0,43 s zamiast ≈0,85 s) [I, z kodu; nie obserwowane w grze].
- Skutek: **kosmetyczny** (tylko wygląd osłony). Naprawa (do rozważenia po zakończeniu analizy, NIE wprowadzona): dodać `0x800AD700–0x800AD760` do `w64_state_ranges`.

## Ogólna lekcja [I]
Warto przeskanować cały kod pod kątem liczników zmniejszanych/zwiększanych przez funkcje biegnące w `RaceRender` poza zakresami cofania (zob. doc 35 skan `an.py`: „stores outside restored”): kandydaci to `0x800AD820`, `0x800AD750/D700`, `0x800AAED8`, `0x800A0F34` (grafika).
**Werdykt Shield: logika OK, jedna wada kosmetyczna (przyspieszone gaśnięcie błysku), ryzyko dźwięku do sprawdzenia.**
