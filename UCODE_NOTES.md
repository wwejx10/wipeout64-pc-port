# Mikrokody RSP w Wipeout 64 (USA, Rev 00) - ustalone z kodu gry

Zrodlo: struktury zadan skladane w funkcjach ~0x80034298, 0x8003459C, 0x8004D4D0.
Przeliczenie: ROM = (RAM & 0xFFFFFF) + 0xC00 (kod i dane ladowane z ROM 0x1000 pod RAM 0x80000400).

| Mikrokod        | tekst RAM  | tekst ROM | dane RAM   | dane ROM | uwagi |
|-----------------|-----------|-----------|------------|----------|-------|
| F3DLX 1.21      | 0x80005950| 0x6550    | 0x80087FD0 | 0x88BD0  | tekst zaczyna sie od `j` |
| L3DEX 1.21      | 0x80006D80| 0x7980    | 0x800887D0 | 0x893D0  | |
| F3D 2.0H (Fast3D)| 0x80007D70| 0x8970   | 0x80088FD0 | 0x89BD0  | napisy "RSP SW Version: 2.0H" i "SGI U64 GFX SW TEAM" sa w jego danych |
| rspboot         | 0x80004A60| 0x5660    | -          | -        | 0xD0 bajtow |

WNIOSEK: wczesniejsze zalozenie "audio ucode ASP 2.0H" bylo bledne - ten napis nalezy do Fast3D.
Mikrokodu audio nie znaleziono; audio jest prawdopodobnie miksowane na CPU (audio.c) i wysylane przez osAiSetNextBuffer.
Wszystkie trzy mikrokody graficzne obsluguje RT64 (F3D, F3DEX/F3DLX 1.21); L3DEX do potwierdzenia.
Szablon zadania (type=1, GFX) w ROM 0x92A20, RAM 0x80091E20.
