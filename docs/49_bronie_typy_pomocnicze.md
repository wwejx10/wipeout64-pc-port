# 49. Typy pomocnicze (10, 11, 21, 26–29, 30), Shield Raider, Energy Sphere etap 2

Legenda: [V] = asembler + skan `an.py` (zapisy poza cofanymi zakresami, dźwięk, RNG, cząsteczki), [I] = wniosek, [?] = nieustalone.

## Łańcuch Shield Raider → typ 21 → typ 30 [V]
1. Pocisk namierzający z `+0x42 == 0x12` (Shield Raider) po trafieniu woła **`func_800388E0`**: wibracja `80049720(0x14,port)`+`80049738(8,port)` dla graczy (porty 0–3), **`func_80042764(0x12, …)`** (typ obrażeń 18), `PlaySfx(0x45,0xFF,0xF,0x100)` (a0=0x45 wg delay slotu), życie pocisku −1, `+0x40 = trafiony`, **zapis `0x800AD78C = właściciel`** (`sw …,-0x2874`), następnie `func_80036A40(…, typ 0x15)` – spawn typu 21.
2. Typ 21, **`func_80038A74`**: czeka aż życie < 2 (odliczanie −1 pod `D_8008A9D0`), potem zapis **`0x800AD78C = encja+0x40`** (cel) i spawn **typu 30 (0x1E)** (pocisk namierzający z `+0x42 == 0x15`, doc 38/39), czyta go bajt `0x800AD78F` jako cel.
3. Typ 30 (`800396B4`) w starcie czyta `0x800AD78F`, w locie przy trafieniu zadaje typ obrażeń 0x15 = 21 (doc 39, korekta w doc 53).

**60 FPS [I]:** `0x800AD78C` to przekaźnik „zapis → natychmiastowy spawn → odczyt przez nowy handler” w obrębie jednej pętli encji. Spawn na klatce skip jest cofany (tablica encji), zapis globalny pozostaje, ale następny zapis poprzedza każdy odczyt – zgodność zachowana. **OK**, o ile pojedyncze spawny nie nakładają się w jednej pętli (nie stwierdzono) [?].

## Typy 26–29 (`func_8003C168`, 338 instr.) [V częściowo]
Skan: 3 funkcje w domknięciu, RNG (`8001CFAC`) – 4 użycia; **brak** zapisów poza cofanymi zakresami, brak dźwięku, wibracji i cząsteczek. Zapisuje pola encji (`+0x10/14/1C`) i tablicę lokalną (`sp+0x18..0x1A`, kolory/zdarzenia), woła `func_80040984`. Wygląda na efekt wizualny (iskry/rozbłysk) – znaczenie typów 26–29 w menu nieustalone [?]. **Ryzyko 60 FPS: brak** (RNG nie cofany → inny wygląd, nie logika).

## Typy 10 i 11 (`8003C7B8`, `8003CBA0`) [V częściowo]
Skan: po 2 funkcje, **zero** zapisów poza cofanymi zakresami, brak dźwięku/RNG/cząsteczek. Wspólne pomocniki (doc 36). **OK.**

## `func_8003E474` [V]
Wołana w wybuchu Thunder Bomb (doc 41): `PlaySfx` ×1 i cząsteczki `func_800683D8`; brak zapisów poza cofanymi zakresami → tylko kosmetyka (podwojenie na klatce skip, doc 41).

## `func_8003B23C` – Energy Sphere etap 2 (530 instr.) [V skan]
Domknięcie 6 funkcji: `PlaySfx` ×3, wibracja ×2, RNG ×1, cząsteczki `800683D8`, `80068604`, `80068664`; zapisy poza cofanymi zakresami **tylko** w `func_80042764` (blokowana hakiem). Logika (życie, ruch, trafienia, typy obrażeń 23/24/25 – doc 37) działa na stanie cofanym. **OK; kosmetyka: podwojone dźwięki/cząsteczki.**

## Nie dotyczy tego dokumentu [?]
Czytanie warunków E-Pak: `0x80094F7E`, `0x80091C28` (doc 48), znaczenie wartości `PlaySfx(0x45)`.
