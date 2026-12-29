# Patches for Zelda64Recomp submodules

The port is built on top of `Zelda64Recomp` (RT64 renderer + N64ModernRuntime). Our changes to those two
libraries are stored here as patches (we do not redistribute their sources):

- `rt64.patch` – applies to `port/Zelda64Recomp/lib/rt64` (Wipeout 64 display-list / RDP / projection fixes, widescreen, free camera hooks, diagnostics, full screen on Linux/SDL)
- `N64ModernRuntime.patch` – applies to `port/Zelda64Recomp/lib/N64ModernRuntime` (multi-controller fix, optional trace output)
- `N64ModernRuntime_komunikaty.patch` – applies to `port/Zelda64Recomp/lib/N64ModernRuntime` after the patch above (`ultramodern/src/mesgqueue.cpp`, `events.cpp`): messages from non-game threads (RSP/RDP task completion, DMA) are delivered in order and are never lost when the target queue is full; only VI/AI retrace messages may be dropped, as on real hardware. Fixes the rare endless loading screen after a race (details: `docs/87_autoload_awarie_i_zawieszenia.md`). If it ever drops such a message in the original order, a line is appended to `w64_msg_log.txt` (max 20 lines)

Run `apply_patches.bat` (Windows) or `bash apply_patches.sh` (Linux) in the repository root once after `git clone --recursive Zelda64Recomp` and before building.
The patches are made against the submodule commits that Zelda64Recomp `dev` pins (rt64 `23cab60`, N64ModernRuntime `df7e820`).
