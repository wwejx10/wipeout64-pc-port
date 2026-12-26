# 80. Missiles – tylne namierzanie („Rear Lock")

Znaczniki: [V] potwierdzone czytaniem kodu ROM-u, [Z] źródło zewnętrzne, [I] wniosek, [?] nieznane, [N] nietestowane w grze.

## Jak tego używać (opis gry) [Z]
- StrategyWiki „Wipeout 64/Weapons": pocisk Missiles jest samonaprowadzający i *może namierzać wrogów z przodu i z tyłu*. Przy tylnym namierzeniu pod ikoną broni miga napis „Rear Lock".
- Wikipedia: „rear-locking missiles" to nowość Wipeout 64 względem 2097 (obok trzech rakiet naraz).
- Z kodu (poniżej) wynika sposób użycia: **trzymać drążek analogowy w dół (ściągnięty do siebie) i wcisnąć strzał (B)**, gdy pod ikoną jest „Rear Lock".

## Kod [V]
Pola statku: `ship+0xC0` flaga „alt", `+0xC1` wybrany cel (−1 = brak), `+0xC2` cel tylny (−1 = brak).

1. **Flaga `+0xC0`** – `func_80027228` (0x80027468..0x80027480), tylko dla statków sterowanych przez gracza: `ship+0xC0 = 1`, jeśli `pad+0xC & 0x40`, inaczej 0.
2. **Bit 0x40 w `pad+0xC`** – `ReadPads` `func_8000F274` (0x8000F598..0x8000F5B0): ustawiany, gdy **oś Y drążka analogowego (bajt +3 danych kontrolera) < −0x1E (−30)**. Pozostałe bity tego słowa: 0x10 = Y > 30 (przód), 0x20 = X > 30 (prawo), 0x80 = X < −30 (lewo). Sens „Y ujemne = w dół/do siebie" to konwencja N64 [I].
3. **Wybór celu przedniego** – `func_8003753C(gracz, statki, typ_broni)`: kandydat z `func_80023588` = statek bezpośrednio *przed* nami w tablicy rankingu (pozycja−1; pomija statki z `ship+0xB0 & 0x81000000`, max 15 prób). Cel przyjęty, gdy różnica sekcji toru (cel − my, z zawinięciem o `D_800A10C2`) jest **w zakresie 5…35**. Aktualny cel jest zachowany, dopóki różnica mieści się w 1…39, inaczej `+0xC1 = −1`. Przy nowym namierzeniu: `D_80091E8C = 10` (licznik HUD [I]) i dźwięk 0x19 (nie dla typu 0xF).
4. **Wybór celu tylnego** – `func_800376B4(gracz, statki)`: kandydat z `func_80023674` = statek bezpośrednio *za* nami w rankingu (pozycja+1, ten sam filtr). Cel przyjęty, gdy różnica sekcji (my − cel, z zawinięciem) jest w **1…39** → `ship+0xC2 = cel`; inaczej `+0xC2 = −1`. Przy celu tylnym licznik bajtowy `0x80091E80[k]` (k = numer gracza 0…3, tylko dla graczy ludzkich) jest zwiększany modulo 20; przy braku celu zerowany [V]. To prawdopodobnie licznik migania napisu „Rear Lock" [I] – jego odczytu poza tą funkcją nie znalazłem [?].
5. **Strzał** – `func_800372B8(statek, ..., właściciel, typ)` (0x80037320..0x80037338): dla gracza ludzkiego i typu broni **2 (Missiles)**, jeśli `ship+0xC0 != 0` i `ship+0xC2 != −1`, to **`ship+0xC1 = ship+0xC2`** – pocisk dostaje cel tylny. Potem `func_80036A40(typ 2)` tworzy pocisk, który leci według doc 38/39 (pocisk z celem leci do niego; z celem −1 leci prosto).

## Wnioski
- „Rear lock" = pocisk Missiles celuje w statek **bezpośrednio za nami w rankingu**, o ile jest nie dalej niż 39 sekcji toru za nami; wymaga trzymania drążka w dół w chwili strzału [V]. Bez tego pocisk celuje w statek przed nami (jeśli jest 5…35 sekcji przed) albo leci bez celu.
- Nie wybiera się dowolnego statku: zawsze najbliższego w rankingu (przód: pozycja−1, tył: pozycja+1) [V].
- Dotyczy tylko graczy ludzkich; boty używają innej drogi [I].
- Nie ma związku z kamerą wsteczną portu (doc 79) – kamera nie zmienia logiki namierzania. Drążek w dół *nie* jest tym samym co przycisk kamery (C-prawo / R1).

## Do sprawdzenia w grze [N]
- Czy napis „Rear Lock" pojawia się przy celu tylnym i czy miga (licznik `0x80091E80[k]`).
- Czy z drążkiem w dół pocisk faktycznie trafia w statek za nami (w 1p).

## Nieznane [?]
- Kto czyta `0x80091E80[k]` i `D_80091E8C` (rysowanie HUD).
- Dokładne znaczenie flag `ship+0xB0 & 0x81000000` w filtrze celu (prawdopodobnie statek wyeliminowany/wyłączony [I]).
