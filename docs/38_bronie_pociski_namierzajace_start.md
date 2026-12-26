# 38. Rodzina pocisków samonaprowadzających – wspólny handler startowy `func_800396B4`

Legenda: [V] = asembler (0x800396B4–0x80039A14), [I] = wniosek, [?] = nieustalone. Używają go typy: **2 (Missiles), 13, 18 (Shield Raider), 30** (doc 36); po starcie encja przechodzi do `func_80038AD8` (duża funkcja lotu/trafienia, 3036 B).

## Etap 1 – start (jednorazowy) [V]
1. Owner z listy 4 graczy (`0x800A5E2C`, `0x800A9F8C/90/94`) → od razu start z `życie = 0xC8` (200). **Owner = AI:** `życie` startowe 0x28 (40) jest najpierw odliczane (`−1` na wywołanie, tylko gdy `D_8008A9D0 ≠ 0`, dopóki życie ≥ 2), a dopiero potem następuje start (życie 200) – czyli **pociski AI startują z opóźnieniem ok. 40 kroków logiki** (≈1,3 s przy 30 Hz) [V logika].
2. **Zajęcie slotu namierzania:** pętla `i = 0..3` po tabeli `tablica_slotów + 0x100 + 8·i` (druga tablica = `D_800A9EB8`, doc: 64 sloty po 8 B; indeksy 32–35); pierwszy wolny (`s16 +4 == 0`) → `slot+4 = 1`, `encja+4 = 0x20 + i`. **Brak wolnego slotu → `życie = 0` (pocisk nie powstaje)** – maksymalnie 4 pociski tej rodziny w locie jednocześnie [V].
3. Cel: `encja+0x40 = ship+0xC1` (indeks celu wybranego przy strzale; −1 = brak), a dla typów 21 i 30 (`encja+0x42 == 0x15`) cel pochodzi z globalnej `0x800AD78F` (bajt +3 słowa `0x800AD78C`, zapisywanego przez `func_80038A74` i `func_800388E0` z `encja+0x40` rozbitego pocisku) [V].
4. Odczyt pozycji/prędkości/kątów strzelającego: `encja+0x2C/30/34 = ship+0x44/48/4C`, prędkość `encja+0x1C/20/24 = ship+0x54/58/5C >> 6`, kąty `encja+0x3C/0x3E = ship+0x74/0x76`, ustawienie obiektu graficznego `func_800199B0`, start ruchu `func_8004069C`; **`ship+0xC1 = −1`** (cel zużyty); **`encja+0x44 = 0x80038AD8`**.

## Związek z 60 FPS [V logika / I wnioski]
- Etap 1 (zajęcie slotu, zapis `ship+0xC1`) wykonuje się w klatce aktualizacji (encja powstaje w `RaceUpdate`). Na klatce pomijanej port **cofa także tablicę slotów** (komentarz w `w64_skip_slots`: bez tego każde zajęcie slotu na klatce pomijanej zostawiało zajęty slot i po kilkunastu strzałach pociski znikały od razu) – ta rodzina jest dokładnie tym przypadkiem, którego dotyczy to zabezpieczenie [V z kodu portu].
- Opóźnienie AI (40 kroków) i życie 200 liczone są raz na krok 30 Hz (odliczanie cofane na klatce pomijanej) [I].
- **Korekta doc 35 §2:** zapis `0x800AD78C` **jest czytany** – jako bajt `0x800AD78F` w `func_800396B4` (skan nie widział dostępu przez `addiu`-bazę). Zapisy tej globalnej w `func_80038A74`/`func_800388E0` leżą poza cofanymi zakresami i są wykonywane przy rozpadzie pocisku (życie=0) także na klatce pomijanej; skutek (cel następnego pocisku typu 21/30 – mogłoby być „podwójnie ustawione") jest nieszkodliwy, bo wartość pochodzi z tej samej encji i jest nadpisywana przy każdym rozpadzie [I].

## Werdykt (etap 1) [I]
OK. Ryzyka: brak (slot cofany; życie i opóźnienie liczone raz na krok). Dalej: lot i trafienie w `func_80038AD8` (następny krok).
