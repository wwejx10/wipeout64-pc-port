# Wipeout 64 – PC port (static recompilation)

A PC port of **Wipeout 64 (USA, Rev 00)** built with [N64Recomp](https://github.com/N64Recomp/N64Recomp), the N64ModernRuntime and the [RT64](https://github.com/rt64/rt64) renderer. The repository contains the port's own code only: the SDL2 engine, the ImGui launcher, build scripts and the recompiler configuration. **No game data is included.** You need your own ROM dump (`baserom.z64`, SHA-1 `54e4795aba4fc326f79d0703ffdb51a212dd4b5c`).

Polish version: [README.pl.md](README.pl.md). Research notes: [docs/](docs/00_START.md).

## Features
- Keyboard, gamepad (rumble) and up to 4 players, remappable in the launcher.
- RT64 renderer (Vulkan / Direct3D 12), Controller Pak save file (`wipeout64_pak.bin`).
- Launcher (Polish / English / Ukrainian) with graphics, audio and controls settings and an in-launcher setup that recompiles the game from your ROM.
- Rear-view camera (port addition): hold C-right (keyboard `L` / pad R1), 1–4 players.
- Optional cheats tab: infinite energy/time/weapons, weapon pool with weights, free camera, ship draw range, lap count (1–5), Phantom Pain (AI drives Piranha II) and more.

## Building (overview)
1. Clone this repository and, next to it under `port/`, `Zelda64Recomp` with its submodules (it provides `lib/rt64` and `lib/N64ModernRuntime`).
2. Put your ROM as `baserom.z64` in the repository root, then run `apply_patches.bat` (applies our patches from `patches/` to RT64 and N64ModernRuntime – **required**, otherwise the game renders incorrectly and crashes).
3. Build the recompiler tools from the sources that come with Zelda64Recomp: run `build_tools.bat` in the repository root (needs Visual Studio Build Tools with C++, CMake and Ninja). It puts `N64Recomp.exe` and `RSPRecomp.exe` into `tools/` (alternatively set `N64RECOMP` / `RSPRECOMP`). Then, in WSL: `bash recomp.sh` (generates `RecompiledFuncs/` from the ROM; never commit it).
4. Windows (PowerShell, from `port\Wipeout64Recomp`): `.\build_clean.bat --recomp` – full build of the engine, the launcher and the game module (`wipeout64_game.dll`). Details: [port/Wipeout64Recomp/README.md](port/Wipeout64Recomp/README.md).
5. Run `Wipeout64Launcher.exe`.

## Files created next to the executable
`w64_config.ini` (settings), `w64_launcher.ini` (launcher state and cheats), `wipeout64_pak.bin` (save), plus `crash_log.txt` / `hang_log.txt` only after a crash or hang.

## License
MIT for the code in this repository (see [LICENSE](LICENSE) and [THIRD_PARTY.md](THIRD_PARTY.md)).
