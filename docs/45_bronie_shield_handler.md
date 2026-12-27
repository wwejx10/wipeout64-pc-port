# 45. Uzupełnienia: handler Shield (8003ED14) i trafienia w 8003FE70

Legenda: [V] = asembler, [I] = wniosek, [?] = nieustalone.

## Handler `func_8003ED14` (wskazywany przez start Shield, doc 44) [V – część]
681 instrukcji; działa wyłącznie pod `D_8008A9D0` (inaczej skok do 0x8003FCE8) → logika raz na krok 30 Hz.
- **Pętla dźwięku osłony** (tylko dla właściciela-gracza): przy `0x800972F8 == 0` woła `func_800700A8(2,…)` + `func_800700CC`, zapisuje uchwyt do `0x800972F8` i ustawia bajt `0x80091F00 = 1`; przy końcu osłony `func_8007006C` i `0x80091F00 = 0`. `0x80091F00` leży w cofanym zakresie, `0x800972F8` NIE – uchwyt dźwięku audio (jak `func_800700A8` w doc 43) [I].
- Liczniki tabel `0x800A..-0x28B0` i `-0x2900` (po 4 × 4 B, na gracza) maleją o 0xA na krok i są obcinane do 0 [V]; wcześniejsze „energia osłony?” było błędne – według doc 46/47 to **licznik błysku osłony po trafieniu** (efekt kosmetyczny, `0x800AD700+4p`/`0x800AD750+4p`, ustawiany na 0xFF w `func_80042764`); `-0x2908…-0x28B2` (s16 na gracza) zerowane po końcu.
- Pozycja osłony = pozycja statku (`+0x2C/30/34 = ship+0x44/48/4C`, ew. przesunięta o prędkość>>6, gdy `ship+0x10 & 4`).
- Życie −1 na krok; przy życiu < 0x14 (20) miganie (zależne od życia); koniec: życie 0, wyzerowanie slotu (`+4`), **zdjęcie flagi `ship+0x10 &= ~0x4000`** [V odczyt końcowych stanów: dalsza część nieczytana].
- Dalej: obracanie modelu osłony (`func_80014C5C` sin/cos, `80019808`, `800199B0`, `80019CE0`, `80019E2C`, `8004FA30` – grafika; `80070048` – audio).

Wniosek [I]: stan (życie, flagi statku, tabele) jest cofany na klatce skip; uchwyt audio `0x800972F8` może zostać ustawiony na klatce skip i nie cofnięty, ale warunek `== 0` zapobiega podwójnemu startowi dźwięku (pierwsze wywołanie ustawi uchwyt, ponowne na update zobaczy ≠0 → pomija) – **możliwy wyciek/rozjazd flagi `0x80091F00`** (cofnięta do 0, a uchwyt ≠ 0: pętla dźwięku nie jest „oznaczona” jako uruchomiona) [?]. Nie zbadane, co czyta `0x80091F00`.

## Trafienia w `func_8003FE70` (doc 44) – typy obrażeń [V]
- Test: `func_8001CEC4(Δ>>2) < 0x64`.
- Gdy życie encji == 1 (ostatni krok): **`func_80042764(0x16, …)`** (typ 22) w obu gałęziach – ze statku z flagą osłony `ship+0x10 & 0x4000` zdejmuje osłonę (`&= ~0x4000`) i kończy (`życie = −1`); bez osłony też typ 0x16.
- Gdy życie ≠ 1 i `ship+0xC8 == 0`: **`func_80042764(0x13, …)`** (typ 19), `ship+0xC8 = 0xF`, cząsteczki `func_80068440`, SFX `PlaySfx(0xA,0xFF,0xF,0x100)`, wibracja `80049738(8,port)`+`80049720(0x14,port)`.
- Statek z flagą `ship+0xB0 & 0x100` przy trafieniu: flaga zdejmowana (`&= 0xFEFF`) i wyjście.
Interpretacja nazwy broni ([?]): kod zachowuje się jak pocisk niszczący osłonę/Stealth, a nie samo włączenie niewidzialności; dokładne przypisanie do nazwy w menu wymaga porównania z `docs` (doc 13/36).

## 60 FPS [I]
Obrażenia blokowane hakiem na klatce skip; flagi `ship+0x10/+0xB0/+0xC8` w tablicy statków (cofane). Kosmetyka: cząsteczki, SFX, wibracja jak doc 41.
**Werdykt: OK; ryzyko do sprawdzenia w grze: pętla dźwięku osłony (uchwyt `0x800972F8`).**
