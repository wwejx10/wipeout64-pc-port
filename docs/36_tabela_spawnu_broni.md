# 36. Tabela spawnu broni (`func_80036A40`) – zweryfikowana, z korektą doc 13

Legenda: [V] = odczytane z asemblera `func_80036A40` (0x80036A40–0x800372B4) i tablicy skoków `0x80001B28` (rom 0x2728, 30 wpisów, **indeks = typ − 1**; typ = `ship+0xBE`), [I] = wniosek, [?] = nieustalone. Nazwy broni wg listy kodów AR (doc 13 część 3) – dopasowanie typu do nazwy [I].

Wspólne wartości z preambuły [V]: domyślne życie encji `t0 = 0x28` (40), `t1 = 0x800396B4` (wspólny handler typów 2, 13, 18, 30), `s7 = 0x100` (znacznik dźwięku dla gracza), `fp = 1`. Spawn szuka wolnego slotu w tablicy encji (krok 0x48), zeruje `0x80091F04` i wpisuje: życie (+0x0), właściciela (+0x41), typ (+0x42), handler (+0x44). Dźwięk startu dla 4 statków graczy: `PlaySfx(id, głośność)`.

| typ (`ship+0xBE`) | broń [I] | handler `+0x44` | życie start | `+0x42` | inne efekty spawnu [V] |
|---|---|---|---|---|---|
| 1 | Rockets | `8003BC14` | 0x28 | 1 | `ship+0xBE=0`; PlaySfx(0x20,0xA0) |
| 2 | Missiles | `800396B4` | 0x28 | 2 | PlaySfx(0x20,0xA0) |
| 3 | Mines | `8003DB88` | 3 (gracz) / 0x2B (AI) | – | brak zapisu `+0x42` |
| 4 | – | brak encji | | | typ pusty |
| 5 | Electro Bolt | `8003D8D8` | 0x28 | 5 | `ship+0xBE=0`; PlaySfx(0x13,0xFF), (0x20,0xFF) |
| 6 | E-Pak | brak encji w tym miejscu [?] | | | zależy od `0x80094F7E`, `0x80091C28`, `g_gameType` (0x800AA024), wpisuje wartość −0x96 na stos; dalej nieczytane [?] |
| 7 | AutoPilot | **brak encji** | | | `ship+0xBE=0`, `ship+0xC6=0x78`, **`ship+0x104 = 0x80020F30`** (przełączenie callbacku statku na `ShipBehavior_C`/AI), `func_80023768(*(0x800AA0A4), idx)`; dźwięk PlaySfx(0xC,0x1E0) |
| 8 | Shield | `8003EB8C` | 0x96 (150) | 8 | `ship+0xBE=0`; (gracz, gdy `*(0x800972F8)==0`) dźwięk `func_800700A8(2,0,0x80,…)` |
| 9 | Turbo Boost | **brak encji** | | | `ship+0xBE=0`, **`ship+0x9C = ship+0x9E`**, `ship+0xA0 = 0xD` (13), PlaySfx(0x27,0xC8) |
| 10 | (pomocnicza) | `8003C7B8` | 1 | 1 | |
| 11 | (pomocnicza) | `8003CBA0` | 1 | 1 | |
| 12 | Quake Disruptor | `8003AD60` | 0x28 | 0xC | PlaySfx(0x24,0xFF) |
| 13 | (nieopisana w AR) | `800396B4` | 0x28 | 2 | PlaySfx(0x20,0xA0) |
| 14 | Thunder Bomb | `8003E2D4` | 0x18 (24) | 0xE | |
| 15 | **Mini Gun** | `8003A2F4` | 0x28 → w etapie 1: 0x96 | 0xF | patrz doc 35 §3 (poprawiony) |
| 16 | Energy Sphere | `8003AFC8` | 0x28 | – | PlaySfx(0x20,0xA0); `ship+0xBE=0` |
| 17 | Power Snare | `8003DD00` | 0x28 | 0x11 | `ship+0xBE=0`; PlaySfx(0x43,0xA0) |
| 18 | Shield Raider | `800396B4` | 0x28 | 0x12 | PlaySfx(0x20,0xA0) |
| 19 | Stealth | `8003FDF8` | 0x96 | 0x13 | |
| 20 | (pocisk Mini Guna) | `8003A3F8` | 0x28 | 0x14 | |
| 21 | (pomocnicza) | `80038A74` | 0x1E | 0x15 | `+0x40 = bajt 0x800AD78F` |
| 22–25 | – | brak encji | | | typy puste |
| 26–29 | (wspólny: miny/rozproszone?) [?] | `8003C168` | 0x28 | = typ | |
| 30 | (pomocnicza) | `800396B4` | 1 | 0x15 | `+0x40 = bajt 0x800AD78F` |

## Korekta doc 13 / doc 35 [V]
- Doc 13 (część 2, tabela „typ → funkcja") ma **przesunięcie o 1** dla większości wpisów (uzyskane z indeksu tablicy zamiast typu = indeks+1). Poprawnie: Mines = `8003DB88` (nie Missiles), Shield = `8003EB8C` (nie AutoPilot), Quake = `8003AD60`, Thunder Bomb = `8003E2D4`, **Mini Gun = `8003A2F4`→`8003A220`**, Power Snare = `8003DD00`, Stealth = `8003FDF8`, Energy Sphere = `8003AFC8` (ta poprawna). Tabela Części 3 (numery broni) pozostaje ważna jako lista numerów.
- Doc 35 §3 opisywał `8003A2F4` jako Thunder Bomb – **to Mini Gun** (typ 15; 150 kroków, w każdym kroku tworzy pocisk typu 20 = `8003A3F8` z losowaniem; flaga `0x800AAED4+gracz` blokuje ponowny strzał). Thunder Bomb to typ 14 (`8003E2D4`, życie 24, woła `func_8003E564`).
- AutoPilot i Turbo **nie tworzą encji** – działają przez pola statku (AutoPilot: podmiana `ship+0x104`; Turbo: `+0x9C/+0xA0`, zob. doc 34).

## Dalej [?]
Każdy handler (czas życia, liczniki, niecofane zapisy, skutki uboczne) – patrz kolejne pliki 37+.
