# 37. Energy Sphere (typ 16) – handler `func_8003AFC8` i rozwiązanie źródła obrażeń 23/24/25

Legenda: [V] = asembler, [I] = wniosek, [?] = nieustalone.

## Spawn i etap 1 – `func_8003AFC8` (0x8003AFC8–0x8003B238) [V]
- Spawn (doc 36): typ 16, handler `8003AFC8`, życie startowe 0x28, `ship+0xBE = 0`, dźwięk PlaySfx(0x20, 0xA0).
- Handler działa jako **dwuetapowy**. Dla encji należących do 4 statków graczy (`0x800A5E2C`, `0x800A9F8C/90/94`; test 0x8003AFE4–B018) wchodzi od razu w etap 1; dla innych statków (AI) czeka: `życie −= 1` tylko gdy `D_8008A9D0 ≠ 0` i życie ≥ 2, po czym dopiero etap 1 (ustawienie życia).
- **Etap 1 (jednorazowy):** `życie = 0xB4` (180 kroków), `encja+0x8 = *(statek+0x8)` (wskaźnik sektora), odczyt **licznika naładowania** `c = s16 D_800AAED8[właściciel]` (0x8003B088) i wybór **typu obrażeń/źródła `encja+0x42`**:
  - `c ≥ 60` → **23 (0x17)** – pełne naładowanie,
  - `30 ≤ c < 60` → **24 (0x18)**,
  - `c < 30` → **25 (0x19)**.
  Następnie licznik jest zerowany (`D_800AAED8[właściciel] = 0`, 0x8003B0C4).
- Dalej: wyszukanie wpisu toru (jak w doc 31), przekazanie pozycji/kierunku strzelającego do `func_8004069C` (ruch/start pocisku, `encja+0xC…`), `encja+0x1C/20/24 = pozycja<<3`, `encja+0x2C/30/34 = pozycja statku`, i **`encja+0x44 = 0x8003B23C`** (etap 2 = duża funkcja pocisku z kolizją i wibracją, doc 09/23).

## Rozwiązanie niewiadomej z doc 23 [V]
Źródła obrażeń typu **23, 24, 25** pochodzą właśnie stąd: `encja+0x42` ustawiane w `func_8003AFC8` (0x8003B0AC) na 23/24/25 zależnie od naładowania Energy Sphere; funkcja `func_8003B23C` przekazuje `encja+0x42` jako typ do `func_80042764` (0x8003BA58, doc 23). Wartość 24 wcześniej przypisywałem do 0x8003B0AC – zgadza się.

## Ładowanie (licznik `D_800AAED8`) a 60 FPS [V logika / I wnioski]
- Licznik rośnie w `func_80027228` (doc 13) – wywoływanej z `ShipBehavior_A` w `RaceUpdate`, więc **tylko 30 Hz**; progi 30 i 60 = 1 s i 2 s przy 30 Hz, tak samo jak na konsoli.
- Etap 1 wykonuje się w `RaceRender` klatki, w której `RaceUpdate` stworzył encję (klatka aktualizacji), więc zerowanie licznika nie dzieje się na klatce pomijanej [I; wynika z tego, że spawn jest w `RaceUpdate`].
- Tablica `D_800AAED8` leży poza cofanymi zakresami, ale jest modyfikowana tylko przez `RaceUpdate`-owe `func_80027228` i przez etap 1 (klatka aktualizacji) – brak rozbieżności [I].
- Etap 2 (`func_8003B23C`): zobacz doc 35 §2 – dźwięk/wibracja/cząsteczki (`800683D8`, `80068604/64`) i RNG nie są cofane na klatce pomijanej → możliwe podwojenie efektu trafienia (kosmetyczne); obrażenia na klatce pomijanej blokuje hak. **Werdykt Energy Sphere: OK funkcjonalnie; ryzyko kosmetyczne (podwójny efekt trafienia)** [I].

## Nieustalone [?]
- Pełny przebieg `func_8003B23C` (ruch, samonaprowadzanie, obrażenia zależne od 23/24/25 – wartości w tabeli skoku 0x80001CC8, doc 23).
