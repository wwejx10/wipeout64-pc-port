# 63. Napisy z ROM → nazwy plików źródłowych i funkcji

Legenda: [V] = napis odczytany z ROM (rom = 0x1000 + (vram − 0x80000400)) i powiązany z funkcją przez parę `lui`/`addiu` w jej kodzie; [I] = wniosek o zakresie pliku (adresy funkcji użytkowników → ciągły obszar kodu); [?] nieustalone. Nazwy plików to oryginalne nazwy z napisów diagnostycznych (`ASSERT`/komunikaty błędów) gry.

## Pliki źródłowe widoczne w ROM i funkcje, które ich używają [V]
| Plik (z ROM) | Napisy (vram) | Funkcje używające | Rola [I] |
|---|---|---|---|
| `audio.c` | `0x80000538` | `0x80008C50`, `0x8000915C` | inicjalizacja/obsługa audio gry |
| `gfx.c` | `0x80000554` | `0x800094D0` | inicjalizacja grafiki, bufory ramek |
| `Scene.c` | `0x800005C8` ("scene.c:LoadPrm…", komunikaty `File %s not found`, `Failed to allocate memory`, `Failed to load file`, `Bad primitive type`; nazwy obiektów: `fannybasher`, `C_CART_1/2`, `M_CART_4`, `V_STEAM`, `J_STEAM`, `flame`, `claw1/2`, `vCount`, `pCount`, `rData->dlist`, `cave_ent`, `caveback`, `shield`) | `0x80009E70` (`LoadPrm`), `0x8000A4A8`, `0x8000A590`, `0x8000ADD0` | ładowanie i budowa modeli PRM (doc 62) |
| `files.c` | `0x80000A30` | `0x8000ED50`, `0x8000EF94` | wczytywanie plików (DMA z cartridge) |
| `Error.c` | `0x80000A40` | `0x8000F194` | obsługa błędów (komunikat dla gracza) |
| (menu błędów) | `BOTTOM C`, `TOP C`, `UNKNOWN INDEX`, `UNKNOWN ACTION` (`0x80000A58…`) | `0x8000F5F4` | ekran/debug przypisania przycisków |
| `Init.c` | `0x80000ABC` ("texture alloc", "Palette alloc", "newTex", "Out of mem: texture/pal/newtex/memBase", "Tim decompress: file %s not found", "Decompress Load: Failed to allocate memory for track vertices", "Decompress(): Failed to load file %s") | `0x8000FE28`, `0x800104DC`, `0x80010714` | dekompresja tekstur/toru, alokacja pamięci przy starcie wyścigu |
| `Ships.c` | `0x80000C82` | (nie znaleziono pary lui/addiu) | statki (nazwa pliku w ASSERT) [?] |
| `Track.c` | `0x80000D24` (InitVertices, InitFaces, InitSections, InitViewList – komunikaty „Failed to allocate memory…”; `Convert track with track10` `0x80000D08`) | `0x80015020`, `0x80015CA0`, `0x80016144`, `0x80016340`, `0x80016590` | budowa toru: wierzchołki, ściany, sekcje, lista widoczności |
| `Initrace.c` | `0x80000EE0` ("InitCheckPoints(): Failed to allocate / load file") | `0x800183B0` | wczytanie punktów kontrolnych toru |
| `Wadfile.c` | `0x80000FA0` | `0x80019010`, `0x80019158` | archiwum WAD (zasoby w jednym pliku) |
| `Skeleton.c` | `0x80001028` | `0x80019780` | animacje szkieletowe |
| `Radius.c` / `Radscn.c` | `0x80001040`/`0x80001080` ("SceneRadiusCheck: Maximum number of objects exceeded", "Not enough memory for section object list", "No memory for global object table") | `0x8001A028`, `0x8001A560` | test promienia/widoczności obiektów sceny |
| `Dynam.c` | `0x80001198` (assert `(*checkPointCount) < MAX_CHECKPOINTS`) | `0x8001F33C` | dynamika/fizyka statków (punkty kontrolne) |
| `collide.c` | `0x80001268` (`playerShip`, `facePtr`) | `0x80023FEC`, `0x80026060` | kolizje statków ze ścianami toru |
| `Race.c` | `0x80001338` (`sroid`, `light`, `RaceCompleteDList`, `PauseDList`, `track`, `weaponGrid`, `challengeMedalObject`) | `0x80029790`, `0x80029A70` (`RaceInit`) | inicjalizacja wyścigu i obiektów |
| `hud.c` | `0x8000144C` (format czasu `%d:%.2d.%.1d` `0x80001424`) | `0x8002B91C` (czas), `0x8002B9E4`, `0x8002CB40`, `0x8002CF44`, `0x8002D350` (HUD: DEMO MODE, PRESS START, LAP RECORD, SESSION BEST, DANGER, CRITICAL SHIELD FAILURE, AUTOPILOT, DISENGAGING, PERFECT LAP, GOLD/SILVER/BRONZE TARGET, FINISH nTH, WRONG WAY, MUSIC TRACK) | wyświetlanie HUD w wyścigu |
| (ekran końcowy) | BAD LUCK, YOU RAN OUT OF TIME, YOUR SHIP WAS DESTROYED, RACE STATISTICS, ELIMINATIONS, CONGRATULATIONS!, Gold/Silver/Bronze challenge, AWARD, NO AWARD, OUT OF TIME, SHIP DESTROYED (`0x800015A4…`) | `0x80030E38` | ekran wyników wyścigu |
| (nagroda) | `EXTENDED TIME` (`0x8000175C`) | `0x800339C0` | komunikat o dodatkowym czasie |
| `loader.c` | `0x800018D8` (+ assert `((u32)glist2D-(u32)&i->dp) < (GLIST_LEN * sizeof(Gfx))` `0x800018A0`, komunikat Rumble Pak `0x80001820…`, `ANTI-GRAVITY`, `RACING LEAGUE`, `F5000`) | `0x80034290` | ekran startowy/ładowania, pytanie o Rumble Pak |
| `Tim.c` | `0x80001928` (`LoadTexture`: File %s not found / Failed to allocate / Failed to load) | `0x800349C0`, `0x80034AE0` | ładowanie tekstur TIM |
| `gfx2d.c` | `0x80001A14` | `0x80034D64`, `0x80035240` | rysowanie 2D (HUD, menu) |
| (nazwy statków/torów) | `VENOM`, `RAPIER`, `PHANTOM`, `SCREW UP` (`0x80001A38…`), tory: `KLIES BRIDGE`, `QORON IV`, `SOKANA`, `DYRONESS`, `MACHAON II`, `TERAFUMOS`, `VELOCITAR` | `0x80035650`, `0x800356C8` | nazwy zespołów i torów w menu |
| `n64render.c` | `0x80002140` | `0x8004F6E4` | warstwa renderowania N64 |
| `plasma.c` | `0x8000226C` | `0x80050BA4` | efekt plazmy |
| (menu) | CONTINUE, ACCEPT, SELECT, QUIT LEAGUE, MULTI PLAYER, F5OOO LEAGUE, FINAL STANDINGS, LOAD AND/SAVE DATA, LOAD DATA, GAME/TEAM/CLASS/TRACK SELECT, BONUS, CHALLENGE(S), TIME TRIAL, WEAPON, SUPER COMBO, GOLD… (`0x800022B4…`) | `0x800518DC`, `0x80056684`, `0x80056330`, `0x80057528`, `0x80059094` | menu główne i wyboru |

## Wnioski dla dalszej pracy [I]
- Napisy `$Revision: x.y $` (np. `1.17`, `7.27`, `1.5`, `1.34`) to znaczniki wersji RCS plików biblioteki/gry; nie mają znaczenia logicznego.
- Zakresy adresów funkcji grupują się według plików: np. `0x8000973C–0x8000A…` Scene/gfx, `0x8000ED50–0x8000F5F4` files/Error, `0x8000FE28–0x80010714` Init, `0x80015020–0x80016590` Track, `0x80019010–0x8001A560` Wadfile/Skeleton/Radius, `0x8001F33C` Dynam, `0x80023FEC–0x80026060` collide, `0x80029790–0x80029A70` Race, `0x8002B91C–0x8002D350` hud, `0x80030E38–0x800339C0` ekran końca/nagrody, `0x80034290–0x80035240` loader/Tim/gfx2d, `0x800518DC–0x80059094` menu.
- Napisy w tej tabeli to najlepsze oryginalne nazwy do **lokalizacji i tłumaczeń** (np. ukraińskie) – komunikaty mają jedno miejsce w ROM (rodata przy `0x80001400–0x80002400`), a używane są w pojedynczych funkcjach (hud/ekran końcowy/menu).
- [?] Nieustalone: napisy w segmencie danych (`0x80087D10+`) nie były jeszcze przeszukiwane pod kątem nazw; `Ships.c` nie ma znalezionego użytkownika.
