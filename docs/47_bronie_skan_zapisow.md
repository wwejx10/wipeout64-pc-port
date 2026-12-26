# 47. Skan: zapisy broni poza cofanymi zakresami (60 FPS)

Metoda [V]: `/tmp/w/an.py` – domknięcie wywołań dla 30 handlerów broni (`8003BC14, 800396B4, 80038AD8, 8003DB88, 8003A7C8, 8003D8D8, 8003CF94, 8003EB8C, 8003ED14, 8003C7B8, 8003CBA0, 8003AD60, 8003833C, 8003E2D4, 8003E564, 8003A2F4, 8003A220, 8003A3F8, 80039A18, 8003AFC8, 8003B23C, 8003DD00, 8003DE8C, 8003FDF8, 8003FE70, 80038A74, 8003C168, 80041B90, 80036A40, 800368E0`), wypis wszystkich zapisów (`sw/sh/sb` przez `lui`+offset) poza `w64_state_ranges`, z pominięciem zapisów wyłącznie z `func_80042764` (blokowana hakiem na klatce skip). Ograniczenie: widzi tylko adresy budowane przez `lui`+offset [?].

| Adres | Kto zapisuje | Znaczenie | Skutek 60 FPS | Ocena |
|---|---|---|---|---|
| `0x800A0F34` | 80038AD8, 80041B90, 8003A7C8, 8003CF94 (+) | licznik grafiki (+1 przy trafieniach/animacji) | rośnie też na klatce skip → animacje zależne od licznika przyspieszone ≤2× [I] | kosmetyka |
| `0x800AAED4–D7` | 8003A220, 8003A2F4 | flaga „Mini Gun aktywny” gracza (odczyt: `func_80027228` @0x800273EC…) | zapis idempotentny; zerowanie na klatce skip następuje ≈1 krok (33 ms) wcześniej niż w oryginale (RaceUpdate następnej klatki aktualizacji widzi już 0) [I] | pomijalne |
| `0x800AD6F0–F3`, `D6F8–FE`, `D740–4E` | 8003ED14 (Shield) | tabele efektu osłony (bajty/s16 na gracza, zerowane na końcu osłony) | zmieniane w każdym RaceRender → patrz niżej | kosmetyka |
| `0x800AD700+4p`, `0x800AD750+4p` | 8003ED14 (−0xA/wywołanie), `func_80042764` (=0xFF) | błysk osłony po trafieniu | maleje 2× szybciej (doc 46) | kosmetyka, do naprawy zakresem cofania `0x800AD6F0–0x800AD760` |
| `0x800AD78C` (bajt `…8F`) | 80038A74, `func_800388E0` | cel namierzania pocisków `+0x42==0x15` (doc 38) | zapis cel/−1 w każdym RaceRender; wartość ostatnia = wartość z klatki skip | do sprawdzenia [?] |
| `0x800AD820` | 8003DE8C (Power Snare), też 8005B19C, 8006C6CC | zerowana flaga (brak odczytu `lui`+offset) | idempotentne | brak wpływu [I] |

Nie wykryto innych zapisów logicznych poza obrażeniami. Pozostałe skutki uboczne to dźwięk/wibracja/cząsteczki/RNG (doc 41).

## Wniosek [I]
Poza wadą kosmetyczną osłony (doc 46) żadna z 30 przeskanowanych ścieżek nie modyfikuje poza cofanymi zakresami stanu wpływającego na obrażenia, życie encji ani wynik wyścigu. Zalecana jedna zmiana (po zakończeniu analizy): zakres cofania `0x800AD6F0–0x800AD760`; opcjonalnie `0x800AAED4–D7`.
