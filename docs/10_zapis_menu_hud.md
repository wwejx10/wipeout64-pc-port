# 10 – Menu, HUD, zapis (frontend.c, hud.c)

## Teksty → funkcje [V]
| Napis | Funkcja | Rola |
|---|---|---|
| `LAP RECORD`, `CRITICAL SHIELD FAILURE`, `AUTOPILOT`, `PERFECT LAP`, `RACE STATISTICS`, `LAP TIMES` | `func_8002D350` | logika wyścigu + komunikaty w wyścigu (wołana z `80034D64`) |
| `NEW LAP RECORD`, `NEW RACE RECORD`, `BEST LAP/RACE TIMES` | `func_8006B2D0`, ekrany końca | rekordy |
| `…DAMAGED OR CORRUPTED` | `func_80057528` (7020 B) | ekran/strona menu: komunikaty Controller Pak, stan zapisu |
| `…DAMAGED.` | `func_8005AC14` (1728 B) | wczytanie/walidacja zapisu |
| `NO WEAPONS`, `TEAM:`, `WEAPONS:` | `func_800604B4` | menu opcji wyścigu |
| `TOP SPEED`, `SHIELD ENERGY` | 80063xxx (statystyki statków) | |
| `ABORT RACE`, `QUIT LEAGUE` | `Racefunc.c` | pauza |

## Zapis (Controller Pak) [I]
Funkcje zapisu/odczytu: `80057528`, `8005A45C` (odczyt pada + pak, 1220 B), `8005AC14`, `80062CF0`, `80063274` (2452 B, rysuje i obsługuje pak). Wszystkie korzystają z `osContStartReadData`/`osContGetReadData` oraz z nienazwanych funkcji libultra PFS (`800783D0`, `80080C50`, `8007A380`, `80086A00`). W porcie zapis jest emulowany plikiem `wipeout64_pak.bin` obok pliku exe.

## Frontend [V]
`FrontendInit 8005C388` → ładuje WAD menu (`80019158`, `StreamRead`), `8005C010`, `80059444`, `8005DDD8`, `8005C268`, `plasma.c 80050BA4`. `FrontendUpdate 8005B2D4` woła strony menu (`80056xxx`, `80057xxx`, `80054xxx`, `80055xxx`) i `PadUpdateAndCheats 80027648`. `FrontendRender 80052334` – `BuildRspTask 8004D470`, `guOrtho`, `guPerspective`, strony `8006448C`, `80063EC0`, `8005DFF0`, `8005CA30`, `800624DC`, `8005C770`.

## Hasła/odblokowania [V]
Komunikaty o odblokowaniach (`BONUS TEAM UNLOCKED: PIRANHA II`, `NEW WEAPON TECHNOLOGY: ALL WEAPONS CAUSE 100% EXTRA DAMAGE`, `PHANTOM/PIRANHA CHALLENGE`) pojawiają się po ukończeniu setów wyzwań (Race / Time Trial / Weapon / Super Combo, złote medale).
