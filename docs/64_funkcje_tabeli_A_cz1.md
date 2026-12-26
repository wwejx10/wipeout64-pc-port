# 64. Funkcje z tabeli A (doc 61) – część 1

Legenda: [V] odczyt asemblera, [I] wniosek, [?] nieustalone. Dane o wołających/globalnych: doc 61.

## `func_8001D540(a0, a1)` – flagi widoczności widoków graczy [V]/[I]
- Wołana tylko z `RaceUpdate` (`0x8004A6F4/A71C/A744/A76C` – po jednym wywołaniu na gracza 1–4) z argumentami: `a0 = (s16) *(wskaźnik_kamery_gracza + 0x98)` (wskaźniki `0x800CBAF4/…BB10/…BB2C/…BB48`), `a1 = indeks statku gracza` (`0x800A5E2C`, `0x800A9F8C`, `0x800A9F90`, `0x800A9F94`) [V].
- Wyznacza numer widoku `p` (0–3) przez porównanie `a1` z indeksami statków graczy, ustawia `*(u16*)(0x80096730 + 2·p) = 1`, po czym zależnie od trybu gry (`*(0x800C5B2C)`, tablica skoków `0x80001158`, 7 wartości) i liczby graczy `0x800C5B30 < 3` **zeruje** tę flagę, gdy `a0` (licznik/numer klatki sekwencji kamery, `cam+0x98`) leży w zakresach (np. `0xA9..0xE1`, `0xB5..0xE7`, `< 0x9A`, `0xCA..0x1C9`…) i statek ma bit `0x8` w `ship+0x10` [V].
- Flaga `0x80096730+2p` jest czytana w `RaceRender` (`0x8004C148`) i `func_8006C678` [V] → [I] **„czy rysować widok/HUD gracza p”** podczas sekwencji wstępnej/kamery – ukrywa elementy w wybranych klatkach sekwencji.
- 60 FPS [I]: wołana tylko w `RaceUpdate` (30 Hz), zakres adresu `0x80096730` leży w przywracanym przedziale `0x800921A0–0x80098000` → bez problemu.

## `func_8001CFD0(statki a0, ?, indeks a2)` – wektor różnicy pozycji statek→cel [V]/[I]
- Brak bezpośredniego wywołującego (`jal`) – wskaźnik funkcji lub nieużywana [?]. Operuje na statku `a0 + a2·0x108`; jeśli `ship+0x10 & 0x10` nie jest ustawione: znajduje punkt toru z `0x8009A98C…`-tablicy sekcji (`*(0x8008A98C)`, rekord 0x14), wywołuje `func_80022F38` (przygotowanie), wybiera dwa obiekty (ship+0x8 → wskaźniki +4/+8/+0xC/+0x10/+0x14, bit `0x1` w `+0x96` rozstrzyga o wyborze) i liczy różnicę pozycji (3 składowe), długość przez `func_8001CEC4`, normalizację ze skalą `ship+0x98` (dzielenia, `break 6/7` przy dzieleniu przez 0/ −1·INT_MIN – standardowe zabezpieczenia MIPS) [V]. [I] kierunek ruchu AI/autopilota względem punktu toru. 
- Port Linux: dzielenia całkowite z kontrolą — rekompilacja zachowuje semantykę; brak ryzyka [I].

## `func_8000973C` (gfx.c) – statyczna lista komend RDP/RSP [V]/[I]
Wołana z `func_800094D0` (`gfx.c`), woła `func_80035498` i `osWritebackDCache` [V]; stosuje stałe komend RDP/RSP (`0xB9000000/4`, `0xBA000000/4` – setothermode L/H, `0xFF500`…) i zapisuje 109 słów komend do bufora; po zapisie wymusza zapis cache [V]. [I] to **budowa stałych display list (inicjalizacja stanu RDP: tryb renderowania, scissor) przy starcie gry**; wykonana raz. W porcie obsługuje ją RT64 – brak zmian.

## `func_80010988` (Init.c) – display lista wczytania tekstury [V]/[I]
Wołana z `func_8000FE28` (`Init.c`: alokacja `texture alloc`/`Palette alloc`), woła `func_800108FC`; budowa komend (`0x07000000…`, `0x073F0000`, `0x07030000` – G_SETTILE/G_LOADTILE/G_LOADBLOCK z zakodowanymi wymiarami) [V]. [I] tworzy listę komend ładowania tekstury do TMEM dla wczytanej tekstury (Tim). Port: bez zmian.

## Podsumowanie dla portu [I]
Wszystkie cztery funkcje mają charakter inicjalizacji/mapowania stanu; żadna nie zawiera zależności od częstotliwości klatek ani sprzętu poza standardowymi komendami RDP. [?] Nieczytane szczegółowo: pełne gałęzie `8001D540` dla poszczególnych trybów gry (7 przypadków), `8001CFD0` po `0x8001D250` (normalizacja i zapis wyniku).
