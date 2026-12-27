# Patches for Zelda64Recomp submodules

The port is built on top of `Zelda64Recomp` (RT64 renderer + N64ModernRuntime). Our changes to those two
libraries are stored here as patches (we do not redistribute their sources):

- `rt64.patch` – applies to `port/Zelda64Recomp/lib/rt64` (Wipeout 64 display-list / RDP / projection fixes, widescreen, free camera hooks, diagnostics, full screen on Linux/SDL)
- `N64ModernRuntime.patch` – applies to `port/Zelda64Recomp/lib/N64ModernRuntime` (multi-controller fix, optional trace output)

Run `apply_patches.bat` (Windows) or `bash apply_patches.sh` (Linux) in the repository root once after `git clone --recursive Zelda64Recomp` and before building.
The patches are made against the submodule commits that Zelda64Recomp `dev` pins (rt64 `23cab60`, N64ModernRuntime `df7e820`).
