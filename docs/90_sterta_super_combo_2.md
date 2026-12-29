# 90. Brak miejsca na stercie w Super Combo Challenge 2 (Sokana) – przeniesienie sterty wyścigu

Data: 29.12.2026. Zgłoszenie użytkownika: „Super Combo wyzwanie 2 wywala grę” (Linux/Steam Deck i Windows).

## 1. Objaw
- [V] Linux: `crash_log.txt` i `coredumpctl`: SIGABRT, stos `func_8004A1EC` (GameThread) → `func_80029A70` (RaceInit) → `func_80043BA0` → `func_80010714` → `func_8000F120` (goły `break`) → `do_break` → `exit`/`abort`.
- [V] Windows: brak nowego `crash_log.txt` (w buildzie Release `assert(false)` jest pusty, `do_break` kończy proces przez `exit(EXIT_FAILURE)`, więc nie ma wyjątku do zapisania).
- [V] `func_8000F120` to funkcja błędu gry (`break 1,7`). `func_80010714` (Init.c, ładowanie plików wyścigu) wywołuje ją z napisem `Out of mem: memBase` (`0x80000BB0`, `Init.c`, linia 940), gdy `HeapAlloc` (`func_8000E990`) zwróci 0.

## 2. Pomiar (cloud, Linux, tryb bez grafiki, bot)
- [V] Żądanie `memBase` = 25 376 B (suma rozmiarów plików grupy + 0x20), a największy wolny blok sterty wyścigu (0x80230400) = 23 088 B (wolne łącznie 26 800 B, rozdrobnione). Brakuje ok. 2,3 KB.
- [V] Sterta wyścigu ma stały rozmiar `0x184C00` (1 592 320 B, `RaceHeapInit` `func_80029A18` i `func_8005C6C8`), za nią na sztywno bufory ramki od `0x803B5000`. Rozmiar nie zależy od `osMemSize`.
- [V] Powtarzalne przy każdym uruchomieniu. Nie zależy od: zapisu (świeży i użytkownika), `fast_start`, fps (20/30/60), `draw_sections` (5/22/25/35 – wolne miejsce po załadowaniu identyczne), zasięgu terenu (100/200 %).
- [V] Inne wyzwania: Super Combo 1, 3, 4 ładują się (SC4 zostaje z ok. 28 KB zapasu), SC2 nie.
- [V, od użytkownika] Ten sam tor (Sokana, tor 3) działa w pojedynczym wyścigu i w Race 5, Time Trial 3, Weapon 5; pada tylko Super Combo 2.
- [V] Porównanie list alokacji Race 5 (tor 3) i SC2: SC2 ładuje więcej danych (m.in. 329 dodatkowych bloków po 296 B, ok. 97 KB, oraz inne pliki).
- [?] Nie ustalono, dlaczego prawdziwy N64 mieści się w tej samej stercie (rozmiar identyczny). Nie zbudowano wersji bez naszych hooków, więc udziału któregoś z nich nie wykluczono.

## 3. Naprawa (v1.3, `gen_toml.py`)
- [V] Dwa haki tuż po oryginalnym `HeapInit` w `func_80029A18` (0x80029A38) i `func_8005C6C8` (0x8005C6E8): zmienna bazy `0x80099618` = `0x80400000`, ponowne `HeapInit(0x80400000, 0x200000)`. Sterta wyścigu i menu ma więc 2 MB w nieużywanej części RDRAM (`0x80400000..0x80600000`; port ma 8 MB; zapasowy bufor `0x80600000` i liczniki `0x807FF...` bez zmian). Reszta kodu czyta bazę z `0x80099618`, więc widzi nowe miejsce.
- [V] Sterta z rozruchu (`func_800661D4`, 0x80230400) zostaje nietknięta. **Pierwsza próba** (hak na wejściu do `HeapInit` dla wszystkich wywołań) nadpisała zmienną bazy w rozruchu i gra nie dochodziła do menu – wycofana.
- [V] Testy w chmurze (Linux, bot): SC2 ładuje się, wyścig działa (ponad 2000 klatek, wolne ok. 500 KB); Race 5, SC4, SC5, SC6, Gold SC, Time Trial 3 – bez awarii; 2 cykle wyścig → menu wyników → NEXT CHALLENGE → wyścig zachowują się tak samo jak ze starym modułem.
- [N] Nie testowano: Windows, Steam Deck, 4 graczy, długa gra, pełny rendering na Linuksie.

## 4. Do rozważenia
- `do_break` w buildzie Release nic nie zapisuje; wpis do `crash_log.txt` (adres gry z `break`) ułatwiłby diagnozę. Nie wprowadzone.
