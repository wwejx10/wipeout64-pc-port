# 41. Mines (typ 3) i Thunder Bomb (typ 14) + ogólna zasada „zdarzenia jednorazowe a klatka pomijana"

Legenda: [V] = asembler (`func_8003DB88`, `8003A7C8`, `8003E2D4`, `8003E564`), [I] = wniosek, [?] = nieustalone. Spawn: doc 36.

## Wspólna pula slotów [V]
Mines i Thunder Bomb zajmują sloty **12–31** (20 slotów, `tablica_slotów + 0x60 + 8·i`, `encja+4 = i + 0xC`); brak wolnego → życie = 0 (broń nie powstaje). Rockets: sloty 0–11, pociski namierzające: 32–35 (doc 38/40).

## Mines (typ 3)
- **Uzbrajanie – `func_8003DB88`:** życie startowe 3 (gracz) lub 0x2B = 43 (AI); dopóki `życie ≠ 1`, odlicza `−1` na krok (tylko gdy `D_8008A9D0 ≠ 0`). Przy życiu 1: zajmuje slot, kopiuje pozycję statku do `encja+0x2C/30/34`, `PlaySfx(0x1D, 0xC8)` (tylko gracz), **życie = 0x1C2 (450 kroków = 15 s przy 30 Hz)**, `encja+0x44 = 0x8003A7C8`. Czyli mina gracza uzbraja się po ~2 krokach, mina AI po ~42 [V logika].
- **Mina uzbrojona – `func_8003A7C8`:** `życie −= 1` (przy 0: slot zwolniony); obrót `encja+0x3C += 0x80`, kołysanie z `func_8001CF50`; **trafienie:** test `func_8001CEC4(Δ>>2) < 0x64` względem każdego statku (pomija wyeliminowane `ship+0xB0 & 0x8000`, reguły właściciela/drużyny jak doc 39; statki z `ship+0xB0 & 0x100` (Stealth) i `ship+0x10 & 0x4000` obsługiwane osobną gałęzią); skutki: `encja+0x40 = trafiony`, życie −1, **`func_80042764(3, …)`** (typ obrażeń 3), SFX `PlaySfx(0xA,0xFF)`, dla trafionych graczy wibracja (`80049738(5,port)`, `80049720(0x14,port)`), spowolnienie (prędkość ×7/8 gracza; `ship+0x98 >>= 3` dla AI), slot zwolniony.

## Thunder Bomb (typ 14)
- **Start – `func_8003E2D4`:** zajmuje slot (12–31), kopiuje pozycję i prędkość (`ship+0x54/58/5C >> 5`), `PlaySfx(0x1D,0xC8)` (gracz), **życie = 0x18 (24 kroki ≈ 0,8 s)**, `encja+0x44 = 0x8003E564`.
- **Odliczanie i wybuch – `func_8003E564`:** `życie −= 1` (tylko gdy `D_8008A9D0 ≠ 0`). Gdy życie dojdzie do 0: ustawia **błysk `D_80091E94[gracz] = 0xFF`** (tablica efektu na ekranie właściciela; leży w cofanym zakresie 0x80089000–0x80098000), `PlaySfx(0xA,0xFF)`, `func_8003E474`; pętla po 15 statkach: **promień wybuchu `func_8001CEC4(Δ>>3) < 0xB54` (2900)**, pomija właściciela i wyeliminowanych; dla trafionych **`func_80042764(0xE, …)`** (typ obrażeń 14), błysk dla trafionych graczy (`D_80091E94[gracz] = 0xFF`), spowolnienie (gracze: prędkość ×1/2 ; AI: `ship+0x98 >>= 1` i szarpnięcie `ship+0x7E/0x80`), wibracja (`80049738(8,port)`, `80049720(0x14,port)`) oraz **cząsteczki** `func_800683D8` (kilka sztuk losowych, RNG `func_8001CFAC`) wokół statku; statek z `ship+0x10 & 0x4000` (osłona) i Stealth (`+0xB0 & 0x100`) – pomijani (po obrażeniach/błysku [kolejność wg kodu]).

## Zasada ogólna – zdarzenia jednorazowe a klatka pomijana [I, wynika z doc 35 §1 i kodu powyżej]
Encje wykonują krok w KAŻDEJ klatce renderu, a stan jest cofany po klatce pomijanej. Sekwencja: klatka aktualizacji A (krok n), klatka pomijana B (krok n+1 „na próbę", potem cofnięty), klatka aktualizacji C (krok n+1 naprawdę). Skutek: **zdarzenie wyzwalane w kroku n+1 (koniec życia bomby, trafienie rakiety w statek, wybuch miny) odpala się po raz pierwszy w klatce B, a po raz drugi w C**.
- Obrażenia/eliminacje: blokowane na B hakiem – liczone raz (w C) → **poprawnie**.
- Błyski i liczniki w cofanym zakresie (np. `D_80091E94`): cofane po B → **poprawnie**.
- Dźwięk (`PlaySfx`), wibracja, cząsteczki (`800683D8`, `800664EC`), RNG: NIE cofane → efekt w B i ponownie w C (≈16 ms później): **wybuch/trafienie pokazuje się 1 klatkę wcześniej i dwukrotnie** (np. gęstsze cząsteczki wybuchu Thunder Bomb). Kosmetyczne [I]; skala (czy pula cząsteczek podwaja liczbę widocznych) – nie sprawdzona w grze [?].

## Werdykty [I]
- **Mines: OK** (logika i obrażenia raz na krok; ryzyko kosmetyczne: dźwięk/wibracja podwojone).
- **Thunder Bomb: OK funkcjonalnie; ryzyko kosmetyczne** (podwójne cząsteczki wybuchu i dźwięk, błysk poprawny).

## Nieustalone [?]
`func_8003E474` (wołane w wybuchu), dokładne wartości obrażeń typów 3 i 14 (tabela doc 23/16), reakcja osłony (Shield) na wybuch.
