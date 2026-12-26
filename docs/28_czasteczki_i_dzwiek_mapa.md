# 28 – Mapa cząsteczek/efektów (`Particle.c.c`) i dźwięku (`audio.c.c`) – pierwszy przegląd

**[V]** = z call-grafu (`pseudo_c/Particle.c.c`, `audio.c.c`: rozmiary w instrukcjach i listy wołających). Treści funkcji NIE analizowałem – to tylko mapa.

## Cząsteczki / efekty (`Particle.c.c`, 2659 linii pseudokodu) [V]
Funkcje wołane z kodu wyścigu (wybór):
| funkcja | instr. | wołana przez |
|---|---|---|
| `func_800664A0` | 19 | `RaceInit` |
| `func_80066C10`, `func_80067A7C` | 29, 300 | `RaceInit`, `func_8006C678` |
| `func_80066B94` | 31 | `RaceStartup` |
| `func_800664EC` | 78 | `func_80023838`, `func_80026060`, `func_800263EC`, `func_8002682C` (kolizje, doc 23), `func_80039A18`, `func_8003CF94` (Electro Bolt) – **efekt trafienia/zderzenia** [I z wołających] |
| `func_80066624` | 78 | `func_80026060` |
| `func_80068370`, `func_800684B8`, `func_80068524`, `func_80068590` | 26–29 | `RaceUpdate` |
| `func_800683D8` | 26 | `func_8003833C`, `func_8003B23C`, `func_8003E474`, `func_8003E564`, `func_80043CC0`, `RaceUpdate` |
| `func_80068440`, `func_80068604`, `func_80068664` | 30, 24, 36 | `func_8003FE70`, `func_8003B23C`, `func_80043CC0` (efekty broni) |
| `func_80066C84`, `func_80067044`, `func_80067F2C`, `func_80068768`, `func_80068E1C`, `func_800694D8` | 240–520 | `func_80043CC0` (duże generatory efektów) |
| `func_8006740C`, `func_8006A748` | 412, 260 | `func_80044B58` |
| `func_80069F60`, `func_8006A3E4`, `func_80069D00` | 280, 188, 119 | `func_800443F4` / `func_80043268` |
| `func_8006A3C0`, `func_8006AB58` | 9, 10 | `RaceRender` |
| `func_8006AFF0` | 184 | `func_8002D350` (HUD), `func_8006CDB0` |
Wniosek [I]: `RaceUpdate` (30 Hz) wywołuje krótkie funkcje aktualizacji/porządkowania efektów (`func_80068370`, `…84B8`, `…8524`, `…8590`), `RaceRender` (60 Hz) – `func_8006A3C0` i `func_8006AB58`. Czy efekty są animowane w tempie 30 Hz, a rysowane 60 Hz, nie sprawdzałem.

## Dźwięk (`audio.c.c`, tylko 271 linii) [V]
`AudioInit` (0x80008C50, wołana z `func_800661D4`) i funkcje pomocnicze `func_80008DA8`, `func_80008E5C` (wołana m.in. z `RaceInit`, ekranów menu), `func_80008F84`, `func_80008FC0/FE4`, `func_80009008` (wołana z `StartRace`, ekranów pauzy), `func_800090C0`, `func_80009128`, `func_8000915C` (221 instr., z `AudioInit`). Właściwy silnik dźwięku (`PlaySfx` 0x80014D38, `audiolib.c`) jest w innych plikach; nie przeglądałem.

## Nieustalone
- Treść wszystkich funkcji wyżej; mapowanie efektów na bronie; czy któraś funkcja efektu zależy od licznika klatek (60 FPS).
