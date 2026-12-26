# 51. Silnik audio – API głosów (start/stop/regulacja) i bezpieczeństwo podwójnych wywołań

Legenda: [V] = asembler (`func_8007006C`, `80073B1C`, `80073BE4`, `80073CB4`, `800700A8/CC/48`), [I] = wniosek, [?] = nieustalone.

## Struktura [V]
Lista głosów audio: liczba w `0x8010 −0x6D68` (`*(0x800F9298)`), wskaźnik tablicy w `0x8010 −0x6D60` (`*(0x800F92A0)`); rekord głosu ma **stride 0x120 bajtów**; identyfikator (uchwyt) głosu w polu `+0x28`/`+0x40` (zależnie od bazy w pętli).

| Funkcja | Działanie | Pola |
|---|---|---|
| `func_8007006C(&uchwyt)` | jeśli `*uchwyt ≠ 0`: `func_80073B1C(uchwyt, 0)`, potem `*uchwyt = 0` | wrapper „zatrzymaj i wyzeruj” |
| `func_80073B1C(h, t)` | pętla po głosach: dla głosów z polem `+0x28 == h` zapisuje `głos[-0xC+0x18] = t` (czas zaniku) i **flagę `+0x18 = max(t,1)`** | zatrzymanie z zanikiem; wartość `0` → 1 |
| `func_80073BE4(h, v)` | dla głosów o uchwycie `h` zapisuje s16 `v` w polu `+0x96` (głośność/panorama?) | regulacja |
| `func_80073CB4(h)` | dla głosów o uchwycie `h` zapisuje float `+0x5C` jako `f2 + f0` w `+0x2C` (wysokość/pitch?) | regulacja |
| `func_800700A8(…)` → `80073918` → `8007556C` | start głosu (zwraca uchwyt) | start |
| `func_80070048(h, v)` | → `80073BE4` (regulacja) | regulacja |

## Wnioski dla 60 FPS [I]
- **Zatrzymanie jest idempotentne:** `func_80073B1C` tylko zapisuje pola głosu, jeśli uchwyt jest nadal na liście; po drugim wywołaniu (klatka skip + klatka aktualizacji, doc 46) zapisuje te same wartości, a dla nieistniejącego głosu nic nie robi (`v0 = 0`). **Podwójne zatrzymanie pętli Shield jest bezpieczne.** [V logika funkcji; nie testowano w grze]
- Regulacje (`80073BE4`, `80073CB4`) też są idempotentne (zapis wartości, nie przyrost).
- Start głosu (`800700A8`) NIE jest idempotentny (alokuje nowy głos): dla pętli Shield jest wołany w klatce aktualizacji (doc 46), więc bez duplikatu. Dla dźwięków startowanych przez `PlaySfx` na klatce skip możliwe podwojenie (doc 41), w `PlaySfx` ograniczone kluczem (`key`) – doc 32.
- Ograniczenie: zakresy tablic głosów (`0x800F92xx` i alokacja) nie są cofane → głos startowany na klatce skip zostaje do końca; uchwyt w cofanym zakresie `0x800972F8` mógłby po cofnięciu dopuścić drugi start – potencjalny wyciek tylko dla pętli rozpoczętych NA klatce skip [?], czego dla Shield nie stwierdzono.

## Nieustalone [?]
Struktura rekordu głosu poza polami wyżej; `func_8007386C`, `func_8007556C` (alokacja/aktualizacja głosu).
