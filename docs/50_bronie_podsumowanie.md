# 50. Bronie – podsumowanie werdyktów (analiza kodu, bez zmian w kodzie)

Źródła: docs 13, 23, 35–49. [V] = z asemblera, [I] = wniosek. Reguła: logika bronie biegnie w każdym `RaceRender` (60 Hz), ale stan jest cofany po klatce pomijanej, obrażenia blokuje hak (flaga `0x807FF1F0`) → logika i obrażenia liczone raz na krok 30 Hz.

| Typ | Broń | Handler (start → lot) | Obrażenia (typ) | Werdykt | Ryzyko | Co sprawdzić w grze |
|---|---|---|---|---|---|---|
| 1 | Rockets | 8003BC14 → 80041B90 | 1 | OK | kosmetyka | – |
| 2 | Missiles | 800396B4 → 80038AD8 | 2 | OK | kosmetyka | – |
| 3 | Mines | 8003DB88 → 8003A7C8 | 3 | OK | kosmetyka | – |
| 5 | Electro Bolt | 8003D8D8 → 8003CF94 | doc 13 | OK | – | – |
| 6 | E-Pak | spawn 80036A40 (bez encji) | −150 energii | OK | brak | – |
| 7 | AutoPilot | bez encji | – | OK | brak | czas 4 s |
| 8 | Shield | 8003EB8C → 8003ED14 | – | OK + wada kosmetyczna | błysk po trafieniu gaśnie 2× szybciej; dźwięk | wygląd osłony po trafieniu; pętla dźwięku |
| 9 | Turbo | bez encji | – | OK | brak | – |
| 12 | Quake | 8003AD60 → 8003833C | 12 | OK | kosmetyka | – |
| 13/18/30 | Pociski namierzające (Shield Raider, typ 21→30) | 800396B4 / 800388E0 / 80038A74 | 2, 18, 21 | OK | niskie | trafienie na zakręcie (półkrokowe opóźnienie statku) |
| 14 | Thunder Bomb | 8003E2D4 → 8003E564 | 14 | OK | podwojone cząsteczki/dźwięk | wygląd wybuchu |
| 15/20 | Mini Gun | 8003A2F4/8003A220 → 8003A3F8 → 80039A18 | 15 | OK | kosmetyka | tempo ognia (co drugi pocisk) |
| 16 | Energy Sphere | 8003AFC8 → 8003B23C | 23/24/25 | OK | kosmetyka | – |
| 17 | Power Snare | 8003DD00 → 8003DE8C | 17 | OK | brak | – |
| 19 | Stealth | 8003FDF8 → 8003FE70 | 22 / 19 | OK (nazwa broni niepewna) | – | efekt w menu |
| 10,11,26–29 | pomocnicze | 8003C7B8/CBA0/C168 | – | OK | RNG nie cofany | – |

## Zalecenia (po zakończeniu analizy; nic nie zmieniano)
1. Dodać do cofanych zakresów `0x800AD6F0–0x800AD760` (błysk osłony Shield; doc 46/47).
2. Opcjonalnie `0x800AAED4–D7` (flagi Mini Guna).
3. Test w grze: Shield (dźwięk, błysk), Thunder Bomb/Mines (dublowanie efektów), Mini Gun.
