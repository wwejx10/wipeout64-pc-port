# 91. Błysk silnika statków SI – jak gra go rysuje (analiza, bez modyfikacji)

Legenda: [V] odczytane z kodu (`RecompiledFuncs`) / zmierzone, [I] wniosek, [?] nieustalone, [N] nie testowane w grze.
Uzupełnia doc 79 i doc 84 §13bl–13cd. **§1–6 to analiza oryginału; zmiana w porcie (v1.3) jest w §7.** (Próba „wstęga dla każdego statku" została cofnięta – psuła wygląd, patrz niżej).

## 1. Dwa różne elementy
Funkcja `func_80071E9C` (wołana z `func_80044B58`) woła dla każdego statku `func_800719D8`, a ta rysuje dwie rzeczy [V]:
1. **Błysk / „gwiazda"** – budowany w `func_800700F0` (15 wierzchołków, bufor w bloku statku `+0x600 + 0x100·widok`). Wołany **bezwarunkowo** (zaraz na początku `func_800719D8`, @0x80071A7C). Rysują go **wszystkie statki, które przejdą warunki z §2**, także SI.
2. **Wstęga płomienia** (24 wierzchołki, 9 wpisów, doc 84 §13bo–13cd) – tylko gdy `(byte 0x800C5B30 == 1 i statek == statek gracza 1)` albo `word 0x800AA088 == 1` (po wyścigu), `bne` @0x80071AF8. Czyli w wyścigu 1 gracza tylko za graczem, w 2–4 graczach za nikim [V]. **Statki SI mają więc błysk, ale nie mają wstęgi** – tak zaprojektowała to gra.

## 2. Kiedy statek dostaje błysk (`func_80071E9C`, 0x80071EF4–0x80072150) [V]
- statek musi mieć `ship+0x10 & 0x200` (flaga „w zasięgu rysowania" ustawiana w `DrawShips`; zasięg zależy od opcji launchera `shipdraw`) – w trybie 1 gracza; w 2–4 graczach zamiast tego bajt `ship+0xFE+widok` (widoczność w danym widoku);
- nie może mieć `ship+0xB0 & 0x8000` (zniszczony/odpadł);
- kwadrat odległości do kamery ≤ `0x04FFFFFF` (`slt` @0x80072060, ok. 9050 jednostek);
- statek gracza 1 z bitem kokpitu `ship+0x10 & 4` – pomijany; w trybie `g_gameType == 1` (Time Trial) rysowany tylko gracz 1 i duch (`word 0x8008A974`, gdy `word 0x8008A9D4 != 0`); przy `g_gameType == 6` i `byte 0x800C5B35 == 2` tylko gracz 1 (doc 84 §13cb).

## 3. Rozmiar i jasność błysku – różnica gracz / SI (`func_800700F0`, 0x80070150–0x80070320) [V]
Wejście: `a3` = numer statku (< 15). Wyliczane są `t8` (skala) i `s0` (przesunięcie bitowe 3 lub 4):
| Statek | Źródło skali | Ograniczenie | `s0` |
|---|---|---|---|
| SI, 1 gracz | `half ship+0x98 << 3` (`ship+0x98` = długość wektora prędkości, doc 58) | `≤ 0x78` | **4** |
| gracz 1, 1P, bit `ship+0x10 & 0x40` ustawiony (domyślnie u wszystkich statków, doc 84, wiersz 880) | `(half ship+0x9C << 16 >> 21) << 3` (`+0x9C` = przepustnica) | `≤ 0x50` | **3** |
| gracz 1, 1P, bez bitu 0x40 | jak SI (`+0x98`) | `≤ 0x78` | 4 |
| 2P/3-4P: statki graczy z bitem 0x40 | jak wiersz 2 (`+0x9C`) | `≤ 0x50` | 3 |
| 2P/3-4P: pozostałe (SI) | `+0x98 << 3` | `≤ 0x78` | 4 |
Wniosek [I]: błysk SI zależy od **prędkości** i jest **większy** (limit 0x78 vs 0x50 i dodatkowe przesunięcie `s0 = 4` skalujące pierwszy wektor bazowy), a błysk gracza zależy od **przepustnicy**. Dlatego SI (zwłaszcza szybkie) mają wyraźny błysk bez żadnej dodatkowej wstęgi.

## 4. Geometria [V częściowo]
- Środek błysku (wierzchołek 10) = środek odcinka A–B głowy bufora wstęgi (`func_800719D8` 0x80071A54–0x80071A78) przeliczony do układu kamery; wokół niego w buforze 15 wierzchołków: pary ±wektor bazowy × `t8 >> 12` (przesunięcia 0x00–0xE4 w buforze, krok 0x10).
- Test `|dot| < 0x2710` (0x800706BC–0x800706D8, iloczyn skalarny wektora środka względem kamery z wektorem osi statku `a1+0xC/0xE/0x10`, `>> 12`): jeżeli **mniejszy** → `G_VTX 0x04003CEF` (15 wierzchołków) + 5 `G_TRI2` (wachlarz wokół wierzchołka 10 – pełna „gwiazda"); jeżeli **większy lub równy** → `G_VTX 0x0400289F` (tylko 10 wierzchołków) – uproszczony krzyż bez wachlarza. [I]: pełny błysk tylko, gdy patrzymy mniej więcej z boku/z przodu osi, uproszczony, gdy kamera jest daleko wzdłuż osi (np. dogoniony statek SI widziany od tyłu z daleka). Dokładny sens wektora `a1` [?].
- Po obu gałęziach: wspólny blok 5 trójkątów `G_TRI2` (`0xB100…406/208/C0E/210`, indeksy 0..9) zakończony `E7000000` (pipe sync).

## 5. Dlaczego „wstęga dla każdego statku" psuła efekt [I, N – obserwacja użytkownika]
Wstęga ma jasność `ship+0x98 >> 1` dla wszystkich oprócz gracza 1P (u gracza `>> 6`, doc 84 §13bn) – czyli ~32× jaśniejszą niż własna – i rysuje się **dodatkowo** na błysku, który SI już mają. Efekt: zmieniony wygląd względem oryginału. Test w chmurze (wstęga rysowana dla 10–14 statków, brak błędów) tylko potwierdzał działanie haka, nie wygląd. Hak został usunięty (nie ma opcji `aiflame`).

## 6. Do sprawdzenia, jeśli kiedyś zmieniać wygląd błysku SI [?]
- Warunek `|dot| < 0x2710` wybierający pełną/uproszczoną gwiazdę: czy to widoczna różnica w grze (np. brak wachlarza przy dalekich SI); ewentualny hak `ctx->r2 = 0` przed `slti` @0x800706D4 wymuszałby pełny błysk – **nie testowane** [N].
- Zamiast limitu `0x04FFFFFF` (zasięg błysku) wystarczy `shipdraw` (flaga `0x200`), jeśli ktoś chce dalszy zasięg – już dostępne w launcherze.

## 7. Zmiana w porcie (v1.3): suwak „Zasięg rysowania statków" = zawsze + błysk w najwyższej jakości [V kod, V test chmura, N wygląd]
Sterowanie: launcher → Obraz → „Zasięg rysowania statków" (100–300%, `shipdraw` = `w64_cheat(18)`). **Maksimum (300%) wyświetla się jako „zawsze"** i znaczy: bez limitu odległości.
- Hak DrawShips przed `0x8001116C` (gen_toml.py): przy `w64_cheat(18) >= 300` próg zasięgu `sp+0x1D8 = 0x3FFFFFFF` (zamiast skalowania procentowego) → flaga `ship+0x10 & 0x200` i bajt `ship+0xFE+widok` są ustawiane dla każdego statku; histereza (`próg + 1700`, hak @0x80011C64) nie przepełnia int32 [V]. Statki za kamerą nadal nie są rysowane (warunek `z > 0` @0x800113CC – nie ruszany) [V].
- Hak w `func_80071E9C` przed `0x80072060`: przy `w64_cheat(18) >= 300` limit odległości błysku (`0x04FFFFFF`) → `0x7FFFFFFF` [V].
- Hak w `func_800700F0` przed `beq` @`0x800706D8`: `ctx->r2 = 1` → **zawsze pełna gwiazda** (15 wierzchołków + wachlarz, §4); dotyczy wszystkich statków i wszystkich wartości suwaka (nie tylko maksimum) [V].
- Poniżej 300% zachowanie jak dotąd (zasięg = % progu gry), z tą różnicą, że błysk jest zawsze pełny.
- Test chmura (Linux, headless, bot, Race 5, suwak wymuszony na 300): wywołania `func_800700F0` obejmują maskę statków `0x7FFF` (wszystkie 15) w każdym oknie 600 wywołań, wyścig bez błędów (`exit=0`) [V]. Wygląd w grze, tryby 2–4 graczy i wydajność przy 15 statkach naraz: [N].
- Nie zmieniono: wielkości błysku (`ship+0x98`/`+0x9C`, §3) – statek stojący ma mały błysk także w pełnej jakości [I].
