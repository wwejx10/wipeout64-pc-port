# 20 – `func_8001DB1C`: krok fizyki/kolizji statku

Oznaczenia: **[V]** = odczytane z pseudokodu (`pseudo_c/Dynam.c.c`, 0x8001DB1C, 1128 instr.), **[I]** = wniosek. Opis wstępny.

## Wywołania [V]
- `ShipBehavior_A` (0x800203D0): gdy `D_800A9EC0[ship] != -1` (statek zniszczony) – wywołanie i natychmiastowe wyjście z callbacku; statek zniszczony jest więc nadal przesuwany tą samą funkcją.
- `ShipBehavior_A` (0x800209E8): w normalnej ścieżce, w każdej klatce logiki.
- Poprzednie założenie (doc 18, „ścieżka zniszczonego statku") było nieścisłe: funkcja jest wspólna dla żywego i zniszczonego statku.

## Co robi [V, fragmenty]
- Czyta wektory prędkości/pozycji statku (`+0x14,+0x18,+0x1C`, `+0x54,+0x58,+0x5C`), tworzy z nich wartości `+0x84,+0x88,+0x8C` (mnożone przez `+0x9C` do kwadratu, `>> 6`), wywołuje `func_8001CEC4` (długość wektora?, wynik trafia do `+0x98` gdy `+0xC6 == 0`).
- Oblicza przesunięcia w klatce (`func_8001CF50`, `>>12`), następnie – gdy sektor toru (`ship+0x8`, flaga `+0x96 & 1`) – wywołuje `func_8001812C`, `func_80026C00`, `func_80026CD0` (test przecięcia z geometrią toru); gdy brak przecięcia ustawia `ship+0x10 |= 0x10` (flaga).
- Dalej `func_80024BF4(ship, bufor)` i modyfikacja `+0x54` przy flagach `+0x10 & 0x20` (kolizja ze ścianą/podłożem).
- Zeruje `ship+0xF5`.
Interpretacja nazw (np. „długość wektora") to [I]; nie sprawdzałem treści `func_8001CEC4`, `func_8001CF50`, `func_80024BF4`.

## Nieustalone
- Pełna logika funkcji (1128 instrukcji): przeczytałem tylko początek (do 0x8001DDF0).
- Znaczenie flag `ship+0x10` (0x10, 0x20, 0x8000, 0x4) i pól `+0x98`, `+0x9C`.
- Zależność od 60 FPS: funkcja jest wołana z callbacku statku (klatki logiki); zachowanie na klatkach pomijanych nieanalizowane.
