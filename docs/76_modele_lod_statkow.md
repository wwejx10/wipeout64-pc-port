# 76. Zawsze najlepszy model statków (LOD0)

**[V]** `DrawShips` (`func_800110A0`) wybiera model z tablicy `sp+0x20C` indeksem `ship+0` (LOD0), `ship+2` (LOD1) albo `ship+4` (LOD2):
- tryb `0x800B A024` == 0/6 i statek = gracz 1 → LOD0; tryb == 1 → LOD0 (ship+0),
- w pozostałych przypadkach (SI, gracze 2–4): odległość < `sp+0x1D4` (0x320 / 0x258 / 0x190 zależnie od liczby graczy) → LOD1, inaczej LOD2 (flaga `sp+0x1BC` = 0 tylko dla LOD2; steruje `SetPrimColor 80014578`).

**Zmiana:** hak w `gen_toml.py` przed `0x80011448` (początek gałęzi odległościowej): zawsze `ship+0`, `sp+0x1BC = 1`, skok do `L_80011484`. Statek Stealth (`ship+0xB0 & 0x100`) rysuje ducha budowanego z `ship+2 & 15` (bez zmian, LOD nie ma znaczenia). Phantom Pain nadpisuje `ship+0/2/4` na początku pętli – spójne.

**[?]** Wpływ na limit wyświetlanych list (`g_dlWrite`) przy 15 statkach w LOD0 – do sprawdzenia w grze. Wymaga `.\build_clean.bat --recomp`. Kopia: `gen_toml.py.bak_pre_lod`.
