# 48. E-Pak (typ 6), AutoPilot (7), Turbo (9) – uruchomienie broni bez encji

Legenda: [V] = asembler (`func_80036A40` zakres 0x80036FC4–0x80037284, `func_80042728`, skan wywołań `g.pkl`), [I] = wniosek, [?] = nieustalone.

## Gdzie to biegnie [V/I]
`func_80036A40` (spawn broni, doc 36) jest wołana z logiki statku (ShipBehavior/`RaceUpdate`), czyli wyłącznie w **klatkach aktualizacji** 30 Hz. Bronie bez encji (E-Pak, AutoPilot, Turbo) zmieniają tylko pola statku/tablice stanu w momencie użycia → **nie mają problemu klatki pomijanej** (brak handlera uruchamianego w `RaceRender`).

## E-Pak (typ 6) [V]
- (Korekta, doc 54: te warunki bramkują tylko wywołanie modyfikatora `func_80042728`, który dla typu 6 nic nie robi – E-Pak ZAWSZE zmniejsza licznik obrażeń o 150.) Warunki: `*(0x80094F7E)`-bajt (`lbu 0x4F7E`, lui 0x8009) ≠ 0 lub bajt `0x80091C28` ≠ 0; `g_gameType` (`0x800AA024`) = 0 lub 3 → gracze (4 sloty) tylko jeśli `lbu 0x5E($t3)` ≠ 0; dla `g_gameType == 6`: sprawdzenie bajtów `+0x15/+0x14` struktury (tryby specjalne) [?].
- Efekt: `func_80042728(&(−0x96), 6)` (korekta wartości zależna od typu 6 – tabela skoku `0x80001C60`, 25 pozycji) i dodanie wyniku do energii gracza w tablicy `0x8009BCE0 + 4·gracz` (lui 0x800A −0x4320); wartość ujemna (−150 = naprawa); wynik poniżej 0 obcinany do 0 [V]. `ship+0xBE = 0` (broń zużyta), `PlaySfx(0x16,0xFF,0x1E,0xF)` ×2 dla gracza.
- Ocena [I]: raz na użycie, tylko w `RaceUpdate`. **OK.** Brak ryzyka 60 FPS.

## AutoPilot (typ 7) [V]
Start (`func_80036A40` @0x80036F70–F80): `ship+0xBE = 0`, `ship+0xC6 = 0x78` (120 kroków logiki = 4 s przy 30 Hz), `ship+0x104 = 0x80020F30`; odczyty `ship+0x104`: tylko `func_8002D350` (HUD) – rysowanie wskaźnika; `ship+0xC6` czytane m.in. w `ShipBehavior_C` (0x80021460, 0x8002168C, 0x8002290C) i w `func_80022E58/9C/B4` (przełączanie AI) – wszystko w `RaceUpdate` [V adresy; semantyka AI [I]].
Ocena: odliczanie `ship+0xC6` w logice 30 Hz → czas działania 4 s. **OK.**

## Turbo (typ 9) [V]
Start: `ship+0x9C = ship+0x9E`, `ship+0xA0 = 0xD`, `PlaySfx(0x27)` (doc 36). Pola ship cofane na klatce skip, wygaszanie w `ShipBehavior_B/C` (30 Hz) – siła rozpędu `+0x9C` tłumiona ×0,75 na krok (doc 34). **OK.**

## Nieustalone [?]
Stosowanie `0x80094F7E`/`0x80091C28` (znaczenie warunków), tryb `g_gameType == 6`, wartość po `func_80042728` dla typu 6, `func_80023768`.
