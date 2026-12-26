# 60. Cząsteczki – pule (Particle.c.c)

Legenda: [V] z asemblera, [I] wniosek, [?] nieustalone.

| Funkcja | Pula | Wpisy | Rola [V] |
|---|---|---|---|
| `func_800664EC(tab a0, ile a1, poz a2, parametry a3)` | tablica `a0`, pierścień 256 (indeks `*(0x80096A08)`, `(i+1) mod 256`), stride **0xA8** | `a1` sztuk | emituje `a1` cząstek: kopiuje pozycję `a2[0..2]`, losowe prędkości `+0x1C/+0x1E/+0x20` = `(rng & 0x3F) − 0x20 + a3[1]/a3[5]`, `+0x18=7`, `+0x24=1`, `+0x25=0`, `+0x22=a1`. RNG `func_8001CFAC` ×3 na cząstkę |
| `func_800683D8(x,y,z,id)` | `0x800E2AB0`, stride 0x18, **0x30 (48)** wpisów | pierwszy wolny (`s16 +0x14 ≤ 0`) | typ 1: życie `+0x14 = 0x11` (17), kolor (0x80,0x80,0x80), `+0xC=1`, `+0x16=id` |
| `func_80068440(x,y,z)` | ta sama pula `0x800E2AB0` | pierwszy wolny | typ 2: życie 0x11, kolor (0x20,0x40,0xC0) niebieski, `+0x16=−1`, `+0x10/+0x12=1` |
| `func_80068604(x,y,z,kolor*)` | `0x800E29F0`, stride 0x18, **8** wpisów | pierwszy wolny | życie `+0x14=0x10`, kolor z 3 bajtów `kolor[0..2]` |
| `func_80068664(poz*, …, życie a2, typ a3)` | `0x800E2720`, stride 0x18, **0x1E (30)** wpisów | pierwszy wolny | życie = `a2`; kolor wg `a3`: `0x19` biały (FF,FF,FF), `0x18` pomarańcz (FF,7F,00), inne (FF,3F,00) |

Pełna pula zajęta → cząstka po cichu pomijana (brak błędu) [V].

## 60 FPS [I]
- Pule nie są w `w64_state_ranges` (nie są cofane na klatce skip) – emisja odbywa się więc zarówno na klatce skip, jak i update (doc 41/47: efekty jednorazowe dublują się). Skutek: 2× więcej cząstek z jednego zdarzenia i szybsze zapełnianie małych pul (8 / 30 / 48 wpisów), więc część efektów może być gubiona przy dużej liczbie naraz.
- [?] Nieustalone: kto zmniejsza `+0x14` (życie) – prawdopodobnie funkcja rysująca cząstki, wywoływana w każdym RaceRender, czyli **60 Hz**; wtedy cząstki żyją 17 klatek = ~0,28 s zamiast 0,57 s (jeśli odliczanie jest w rysowaniu) – do sprawdzenia w następnym kroku (znaleźć czytelników `0x800E2AB0` / `+0x14`).

## Uzupełnienie – kto odlicza życie cząstek [V]
- Aktualizacja/rysowanie pul: `func_80043CC0` (wołana z `RaceRender` `0x8004C148`, adres wywołania `0x8004CF3C`) → `func_80067F2C` (pula `0x800E29F0`, odlicza `+0x14` o 1: `0x80067FEC`), `func_80066C84` (pula `0x800E2AB0`, zapis `+0x14` w `0x80066D94`), `func_80067044` (pula `0x800E2720`, zapis `+0x14` w `0x80067188`); wywołania z `0x80044204/0x8004427C/0x800442F8` [V].
- Inicjalizacja pul: `func_80066C10` (zeruje 0x30 wpisów puli `0x800E2AB0`) wołana z `0x8002A1AC` i `0x8006C930`; `func_80056330` zeruje `0x800E29F0/0x800E2AB0` przy starcie [V].
- **Wniosek [V+I]:** `RaceRender` biegnie 60 Hz (także na klatkach skip), pule `0x800E....` leżą poza `w64_state_ranges` → życie cząstek (17 / 16 / `a2` klatek) odlicza się **2× szybciej niż w oryginale** (30 Hz): np. 17 klatek = ~0,28 s zamiast ~0,57 s. Emisja z `RaceUpdate` nadal jest 30 Hz, a efekty jednorazowe na klatce skip mogą się dublować. Ruch cząstek (przesunięcia w tych funkcjach) też zachodzi co klatkę – cząstki poruszają się dwa razy szybciej i znikają dwa razy szybciej → **trajektoria ta sama, a czas krótszy** (zakładając ruch na klatkę, nie na czas) [I, do potwierdzenia w ruchu `+0x00..+0x10`].
- Pierścień `0x80096A08` (indeks emisji `func_800664EC`) leży w cofanym zakresie `0x800921A0–0x80098000` [V]; tablica docelowa `a0` (stride 0xA8) – nieustalona [?].
- [I] Ewentualna poprawka (NIE zaimplementowana): odliczać życie cząstek tylko w klatkach update (np. pomijać `func_80067F2C/80066C84/80067044` na klatce skip) albo dodać pule `0x800E2720–0x800E2C00` do przywracania stanu.

## Wdrożona poprawka (2026-12-26) [V kod, test w grze: czeka na użytkownika]
`libultra_stubs.cpp`, tablica `w64_state_ranges`: dodano dwa zakresy przywracane po klatce pomijanej (skip): **`0x800E2720–0x800E2F30`** (trzy pule cząstek, razem 0x810 B, ciągłe) oraz **`0x800AD6F0–0x800AD760`** (liczniki migotania tarczy po trafieniu, `func_8003ED14`). Bufor `w64_state_save` powiększono do 0x10000 B (suma zakresów 0xF8B0). Skutek: życie i ruch cząstek oraz zanik migotania tarczy liczone są raz na krok logiki (30 Hz), jak w oryginale. Kopia: `src/libultra_stubs.cpp.bak_pre_particles`. Przebudowa: `.\build.bat`.
