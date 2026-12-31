# Patches for Zelda64Recomp submodules

The port is built on top of `Zelda64Recomp` (RT64 renderer + N64ModernRuntime). Our changes to those two
libraries are stored here as patches (we do not redistribute their sources):

- `rt64.patch` – applies to `port/Zelda64Recomp/lib/rt64` (Wipeout 64 display-list / RDP / projection fixes, widescreen, free camera hooks, diagnostics, full screen on Linux/SDL)
- `N64ModernRuntime.patch` – applies to `port/Zelda64Recomp/lib/N64ModernRuntime` (multi-controller fix, optional trace output)
- `N64ModernRuntime_komunikaty.patch` – applies to `port/Zelda64Recomp/lib/N64ModernRuntime` after the patch above (`ultramodern/src/mesgqueue.cpp`, `events.cpp`): messages from non-game threads (RSP/RDP task completion, DMA) are delivered in order and are never lost when the target queue is full; only VI/AI retrace messages may be dropped, as on real hardware. Fixes the rare endless loading screen after a race (details: `docs/87_autoload_awarie_i_zawieszenia.md`). If it ever drops such a message in the original order, a line is appended to `w64_msg_log.txt` (max 20 lines)
- `N64ModernRuntime_fps.patch` – applies to `port/Zelda64Recomp/lib/N64ModernRuntime` after the two patches above (`ultramodern/src/events.cpp`, `ultramodern.hpp`): the VI thread frequency is adjustable at run time (`ultramodern::set_vi_rate`, default 60 Hz; used by the FPS limit in the launcher), audio interrupts stay at 60 per second, and the screen update uses the VI registers after the update (the buffer set by the last `osViSwapBuffer`).
- `rt64_hud_okna.patch` – applies to `port/Zelda64Recomp/lib/rt64` after `rt64.patch` (`src/gbi/rt64_gbi_extended.cpp`, `s2dDraw`): HUD sprites tagged by the game (bits 12..15 of the Sprite2D draw word = window layout 1..8, bit 11 = centre by own position) are drawn centred in the player's enlarged window with a widened scissor; the start countdown ring and weapon icon are centred the same way; the pause darkening is stretched to the whole screen; vertical shifts are rounded to whole N64 pixels (otherwise RT64 shifts the texture by a row). Used by the always-on "player windows fill the screen" feature in 2-4 player races (`docs/100_okna_graczy_na_caly_ekran.md`). `apply_patches` skips `rt64.patch` when this one is already applied.

Run `apply_patches.bat` (Windows) or `bash apply_patches.sh` (Linux) in the repository root once after `git clone --recursive Zelda64Recomp` and before building.
The patches are made against the submodule commits that Zelda64Recomp `dev` pins (rt64 `23cab60`, N64ModernRuntime `df7e820`).
