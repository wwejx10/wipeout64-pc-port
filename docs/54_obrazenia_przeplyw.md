# 54. `func_80042764` – przepływ obrażeń (ochrona, modyfikator, Shield Raider, eliminacja)

Legenda: [V] = asembler (`func_80042764` 0x80042764–0x80043244, `func_80042728`, tablica skoku ROM `0x80001C60`), [I] = wniosek, [?] = nieustalone. Uzupełnia doc 53.

## Kolejność kroków [V]
1. **Odrzucenie:** natychmiast wychodzi (bez zmian), gdy `ship+0xFC (s16) ≠ 0` (statek wyeliminowany / w trakcie), gdy ofiara jest graczem 1–4 z flagą pomijania w strukturze `0x800AA010…` (dla gracza 0: `*(0x800AA010)`≠0, graczy 1–3 analogicznie `0x800AA014/18/1C`, tylko przy `0x800C5B30 ≥ 2/3/4` – liczba graczy) lub gdy `*(0x800AA088)` (tu: `0x800AA088 − …` `-0x5F78`) == 1 [V; flagi per gracz doc 33].
2. **Wartość** z typu (doc 53; dla typu 128/129/130 specjalnie).
3. **Ochrona:** jeśli ofiara ma `ship+0x10 & 0x4000` (osłona Shield) lub `ship+0xB0 & 0x100` (Stealth) lub `g_gameType (0x800AA024) == 1`, albo `g_gameType == 6` i `0x800C5B35 == 2` → **dodatnia wartość = 0** (ujemne – naprawy – przechodzą) [V @0x80042B28].
4. **Modyfikator `func_80042728(&wartość, typ)`:** wywoływany, gdy (`0x80094F7E ≠ 0` lub `0x80091C28 ≠ 0`) i (`g_gameType` ∈ {0,3}: źródło `s4`≠0, właściciel `s4+0x41` jest graczem i `0x800C5B7E ≠ 0` albo `g_gameType == 6` z warunkiem na `0x800C5B20`-struktury i ofiara ≠ gracz 0). **Podwaja wartość** dla typów **1, 2, 3, 5, 12, 14, 15, 17, 18, 19, 22, 23, 24, 25** (tablica skoku ROM `0x80001C60`; typy 4, 6–11, 13, 16, 20, 21 – bez zmiany) [V]. `0x800C5B7E` jest ustawiane w `0x80027AF4` i `0x800545F4`, `0x80094F7E` w `0x8005AA7C`, `0x80091C28` w `0x80027AC0` [V adresy; znaczenie w menu – prawdopodobnie opcja/cheat „podwójne obrażenia” [?]].
5. **Typ 18 (Shield Raider) – osobna ścieżka:** zamiast dodawać, ustawia licznik obrażeń ofiary `tabela[ofiara] = max−9`, jeśli `tabela+9 < max`, w przeciwnym razie `max+1` (zniszczenie); `max = func_80020CF8(ofiara)` [V @0x80042C14–0x80042C50]. Czyli Shield Raider zostawia ofierze 9 jednostek energii (lub niszczy, gdy jest już ≤ 9).
6. **Pozostałe typy:** `tabela[ofiara] += wartość` (tablica `0x8009BCE0`, doc 48); wynik < 0 → 0; flaga `*(0x80091C26)`≠0 i ofiarą jest gracz 0 → licznik zerowany (**nieśmiertelność** – prawdopodobnie cheat) [V @0x80042C90–0xA4].
7. **Eliminacja:** gdy `tabela[ofiara] ≥ func_80020CF8(ofiara)` (max energii) i (dla typów ≥ 0x80: `0x80099EC0 + 4·ofiara == −1`) – ofiara jest eliminowana: dźwięki, zatrzymanie pętli Shield (`0x8009730C`), wyzerowanie liczników gracza, licznik zabójstw źródła `ship+0xF0 += 1` (@0x80042EF0, doc 18/23), dla gracza 1–4 odliczanie `0x3C` (60 kroków) przed ponownym startem itd. [V częściowo; dalsza część 0x80042D74–0x80043244 nieczytana szczegółowo [?]].

## Wnioski [I]
- Typ 21 (−50, doc 53) jest naprawą ofiary (krok 6, wartość ujemna) – pocisk typu 30 z `+0x42 == 0x15` leczy trafiony statek o 50 [?: znaczenie w menu].
- Typ 22 (10000) przechodzi krok 6 → natychmiastowa eliminacja (chyba że krok 3 zeruje: osłona/Stealth).
- Brak „skalowania ×0,5” dla zwykłych broni (poprawka doc 53); jedyny mnożnik to ×2 z kroku 4.
- Wszystkie kroki są blokowane hakiem na klatce skip (doc 35), więc obrażenia i eliminacje liczone raz.

## Nieustalone [?]
Znaczenie `0x80094F7E`, `0x80091C28`, `0x800C5B7E`, `0x80091C26`; dokładny przebieg eliminacji po 0x80042D74; `func_80020CF8` (max energii – prawdopodobnie zależny od statku/trudności).
