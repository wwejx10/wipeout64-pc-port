# 44. Power Snare (typ 17), Stealth (19), Shield (8) – start i lot

Legenda: [V] = asembler, [I] = wniosek, [?] = nieustalone. Funkcje: `8003DD00`/`8003DE8C` (Power Snare), `8003FDF8`/`8003FE70` (Stealth), `8003EB8C` (Shield). Skan side-effectów `/tmp/w/an.py`.

## Uzupełnienie doc 43 [V]
Pocisk Mini Guna zadaje **typ obrażeń 0xF (15)** (`addiu $a0,$zero,0xF` @0x80039F54 przed `func_80042764`).

## Power Snare (typ 17)
- **Start `8003DD00`:** życie gracz 0xF0 (240), AI czeka do <2 (pod `D_8008A9D0`); wybiera cel – statek z pętli po sąsiednich sektorach (do 10 kroków `+8`), zapisuje `+0x18` = sektor docelowy, `+0x28` = flaga (`ship+0x10 & 0x20`), handler `+0x44 = 0x8003DE8C`, woła `func_80044DF8` (ustawienie pozycji/tła).
- **Lot `8003DE8C`:** pod `D_8008A9D0`; zapisuje pozycje w tablicy efektów (`+0x10/11/12`), sprawdza trafienie w statki; trafienie → **`func_80042764(0x11, …)` = typ obrażeń 17**, `func_80043954`, losowe zaburzenie statku (`ship+0x98`, `+0x7E`, `+0x80` – RNG `8001CFAC`), `PlaySfx(0x41,0xA0,0xF)`, wibracja `80049738`/`80049720`, życie = −1.
- Zapis poza cofanymi zakresami poza `func_80042764`: **`0x800AD820 = 0`** (@0x8003E1F0; też @0x8005B19C, 0x8006C6CC). Pod tym adresem nie znaleziono odczytu (skan `lui`+offset) [?]; wygląda na flagę kasowaną – brak wpływu na logikę w znanym kodzie.

## Stealth (typ 19)
- **Start `8003FDF8`:** `ship+0xB0 |= 0x100` (flaga niewidzialności/„stealth”), handler `+0x44 = 0x8003FE70`; dla gracza wyciszenie dźwięków przez `func_80070048(…,0x32)` dla obiektów `0x80097304/0x80097308` [I: audio].
- **Lot `8003FE70`:** pod `D_8008A9D0` odlicza życie (0x96 = 150 kroków); po końcu `ship+0xB0 &= 0xFEFF`. Trafione przez inne bronie statki ze Stealth są pomijane (doc 41, `ship+0xB0 & 0x100`). Dodatkowo własny test trafienia `func_8001CEC4(Δ) < 0x64`, trzy wywołania `func_80042764` (wartości typu [?]), wibracja, `PlaySfx`, cząsteczki `func_80068440`.
- Flaga `ship+0xB0` leży w tablicy statków (cofana na klatce skip) → spójna.

## Shield (typ 8)
- **Start `8003EB8C`:** zeruje wskaźniki stanu (`0x800A..-0x28B0/-0x2900`), znajduje wolny slot w tabeli (4 sloty × 8 B od `+0x140`, `+4 = 1`), życie = slot+0x28, kopiuje pozycję statku do `+0x2C/30/34`, `func_800199B0` (kąty), **`ship+0x10 |= 0x4000`** (flaga osłony używana w hit-testach broni), handler `+0x44 = 0x8003ED14`; brak slotu → życie 0.
- Odliczanie/koniec osłony (`8003ED14`) – nie czytane [?].

## 60 FPS [I]
Wszystko pod `D_8008A9D0` (raz/krok); flagi w tablicy statków cofane; obrażenia blokowane na klatce skip. Efekty kosmetyczne jak doc 41. **Werdykt: Power Snare OK, Stealth OK (wartości obrażeń niezweryfikowane), Shield start OK, koniec osłony niezweryfikowany.**
