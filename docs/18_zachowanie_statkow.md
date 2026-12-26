# 18 – Zachowanie statków (callback +0x104): wstępne ustalenia

Oznaczenia: **[V]** = odczytane z pseudokodu, **[I]** = wniosek. Analiza statyczna, niepełna.

## Mechanizm [V]
Każdy statek (struktura 0x108 B) ma w polu `+0x104` wskaźnik na funkcję zachowania. Trzy znane: `ShipBehavior_A` (0x8002033C), `ShipBehavior_B` (0x80020C40), `ShipBehavior_C` (0x80020F30, ~2046 instrukcji – główna jazda).

## ShipBehavior_B – animacja startowa [I]
- Używa licznika w polu `+0xE4`: przy wartości 200 zapisuje bieżące `+0x48` do `+0xEC` (baza), a w każdej klatce ustawia `+0x48 = baza + (sinus(...) >> 7)` (`func_80014C5C` = funkcja sinus) i zmniejsza licznik.
- Gdy licznik dojdzie do 0, ustawia `+0x104 = ShipBehavior_C` (przejście do normalnej jazdy).
- Wniosek: lekkie kołysanie statku (oś `+0x48`) przed startem wyścigu/po wejściu na tor. Nie zbadałem, co dokładnie oznacza `+0x48` (wysokość lub pochylenie).
- 60 FPS: licznik jest zmniejszany tylko w klatkach logiki (tablica statków jest przywracana po klatce pominiętej), więc długość animacji się nie zmienia [I].

## ShipBehavior_A [I]
- Na początku sprawdza `D_800A9EC0[numer statku]`: wartość różna od −1 → wywołuje `func_8001DB1C(statek, ...)` (krok fizyki, doc 20) i kończy; wartość −1 → normalna ścieżka (maska `+0xB0 & 0x8000`, licznik `+0xC4`, zerowanie flagi `+0x10 & ~0x8000`).
- **Korekta (zweryfikowane w kodzie):** wcześniejsze twierdzenie „D_800A9EC0 zapisywane tylko przy inicjalizacji" było błędne – zapisy 60/6 są w `func_80042764` i `ShipBehavior_A` (doc 11).

## Czego nie wiem
- Pełnej logiki `ShipBehavior_C` (sterowanie SI, wybór linii, użycie broni, tarcze).
- Kto odlicza `D_800A9EC0` (60/6) w dół.
- Znaczenie pól `+0xC4` (licznik), `+0xE4`, `+0xEC`.
