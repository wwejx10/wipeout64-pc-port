# Wipeout 64 (USA) Rev 00 - przygotowanie pod statyczna rekompilacje (N64Recomp)

ROM: baserom.z64, NWPE Rev 00, SHA-1 54e4795aba4fc326f79d0703ffdb51a212dd4b5c

## Mapa ROMu (zweryfikowana na tym ROMie)
| ROM            | RAM          | Zawartosc                                             |
|----------------|--------------|-------------------------------------------------------|
| 0x1000-0x10F4  | 0x80000400   | boot: entrypoint, czyszczenie BSS, wywolanie func_80065BB0 |
| 0x10F4-0x9850  | 0x800004F4   | DANE: napisy (audio.c, gfx.c...), tablice skokow      |
| 0x9850-0x88910 | 0x80008C50   | KOD gry + libultra (ok. 127 tys. instrukcji, ~1060 funkcji) |
| 0x88910-0x992F0| 0x80087D10   | mikrokody F3DLX 1.21, L3DEX 1.21, audio 2.0H + dane   |
| 0x992F0-...    | (BSS: 0x800986F0-0x800FF0E0, bez bajtow w ROM) |       |
| 0x992F0-0x3C0000 | -          | assety (prawdopodobnie audio; format niepotwierdzony) |
| 0x3C0000-0x7FFFFF | -         | assety (format/kompresja nieznane)                    |

Stos: 0x803FFFF0. Nieudane trafienia z wczesniejszej analizy (BSS 0x800A86F0 itd.) byly bledne
o 0x10000 - poprawne wartosci sa w tabeli wyzej (odczytane z petli czyszczacej BSS).

## Pliki
- wipeout64.yaml - konfiguracja splat (sprawdzona: `splat split` przechodzi bez bledow)
- symbol_addrs.txt - nazwy funkcji (placeholdery func_XXXXXXXX) - tu nazywaj libultra
- wipeout64.mk, build_elf.sh - budowa wipeout64.elf (WSL)
- wipeout64.toml - konfiguracja N64Recomp
- hw_functions.txt - funkcje dotykajace rejestrow sprzetu (kandydaci na libultra)
- asm/1000.s - STARY plik z pierwszej proby, nieuzywany, mozna skasowac

## Budowa (w WSL)
    cd "/sciezka/do/repozytorium"
    bash build_elf.sh
