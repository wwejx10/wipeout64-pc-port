# Wipeout 64 – PC port (static recompilation)

A PC port of **Wipeout 64 (USA, Rev 00)** built with [N64Recomp](https://github.com/N64Recomp/N64Recomp), the N64ModernRuntime and the [RT64](https://github.com/rt64/rt64) renderer. The repository contains the port's own code only: the SDL2 engine, the ImGui launcher, build scripts and the recompiler configuration. **No game data is included.** You need your own ROM dump (`baserom.z64`, SHA-1 `54e4795aba4fc326f79d0703ffdb51a212dd4b5c`).

Polish version: [README.pl.md](README.pl.md). Research notes: [docs/](docs/00_START.md).

## Features
- Keyboard, gamepad (rumble) and up to 4 players (player windows fill the whole screen, HUD centred per window), remappable in the launcher.
- RT64 renderer (Vulkan / Direct3D 12 on Windows, Vulkan on Linux), Controller Pak save file (`wipeout64_pak.bin`).
- Graphics options in the launcher: resolution (native, native x2 or a fixed size), FPS limit (35–360 or unlimited) with V-Sync option and frame-rate independent game logic, track draw distance and scenery range (how far terrain and background objects are drawn around the track, 1 player).
- Launcher (Polish / English / Ukrainian) with graphics, audio and controls settings and an in-launcher setup that recompiles the game from your ROM.
- Rear-view camera (port addition): hold C-right (keyboard `L` / pad R1), 1–4 players.
- Optional cheats tab: infinite energy/time/weapons, weapon pool with weights, free camera, ship draw range (max = always), FPS counter on screen, unlock all challenges (no medals), lap count (1–5), Phantom Pain (AI drives Piranha II) and more.

## Building on Windows (overview)
1. Clone this repository and, next to it under `port/`, `Zelda64Recomp` with its submodules (it provides `lib/rt64` and `lib/N64ModernRuntime`).
2. Put your ROM as `baserom.z64` in the repository root, then run `apply_patches.bat` (applies our patches from `patches/` to RT64 and N64ModernRuntime – **required**, otherwise the game renders incorrectly and crashes).
3. Build the recompiler tools from the sources that come with Zelda64Recomp: run `build_tools.bat` in the repository root (needs Visual Studio Build Tools with C++, CMake and Ninja). It puts `N64Recomp.exe` and `RSPRecomp.exe` into `tools/` (alternatively set `N64RECOMP` / `RSPRECOMP`). Then, in WSL: `bash recomp.sh` (generates `RecompiledFuncs/` from the ROM; never commit it).
4. Windows (PowerShell, from `port\Wipeout64Recomp`): `.\build_clean.bat --recomp` – full build of the engine, the launcher and the game module (`wipeout64_game.dll`). Details: [port/Wipeout64Recomp/README.md](port/Wipeout64Recomp/README.md).
5. Run `Wipeout64Launcher.exe`.

## Downloads and platforms
- **Windows 10/11 (x64):** `Wipeout64-PC-Port-v1.4-win64.zip` – unpack, run `Wipeout64Launcher.exe`, pick your ROM.
- **Linux / Steam Deck (x64):** `Wipeout64-PC-Port-v1.4-linux-x64.zip` – unpack, run `./launcher` (or `./Wipeout64Launcher`), pick your ROM. Needs a recent distribution (glibc 2.38+, e.g. SteamOS 3.5+, Ubuntu 24.04+). On first start the launcher recompiles the game from your ROM and builds the game module (it uses the system `gcc`/`clang` + `cmake` + `ninja`, or downloads a portable conda-forge toolchain when they are missing – internet needed once, several hundred MB, removed afterwards). Tested on a Steam Deck up to v1.2.1; v1.4 was checked on Linux without a GPU (full setup, races, 1–4 players), not yet on a Steam Deck.

Neither package contains the ROM or any game code; both are generated on your machine from your own dump.

## Building on Linux (Ubuntu/Debian)
```
sudo apt install git clang lld cmake ninja-build pkg-config python3 libsdl2-dev libvulkan-dev libfreetype-dev libx11-dev libxrandr-dev libgtk-3-dev libasound2-dev
git clone https://github.com/wwejx10/wipeout64-pc-port && cd wipeout64-pc-port
(cd port && git clone --recursive https://github.com/Zelda64Recomp/Zelda64Recomp)
bash apply_patches.sh        # our patches for RT64 and N64ModernRuntime - required
bash build_tools.sh          # builds tools/N64Recomp and tools/RSPRecomp
cp /path/to/baserom.z64 .    # your own ROM
cd port/Wipeout64Recomp && bash build_linux.sh   # builds build/Wipeout64Recompiled and build/Wipeout64Launcher
cd build && ./Wipeout64Launcher
```
The launcher then runs the setup (recompilation + game module build) from your ROM. Manual alternative: `bash recomp.sh` in the repository root, `bash build_module_linux.sh` in `port/Wipeout64Recomp`, then `./Wipeout64Recompiled /path/to/baserom.z64`. Controllers: any SDL2 game controller works; on Steam Deck keep Steam Input enabled and remove phantom controllers (e.g. an unused "Xbox 360" entry) in the controller settings.

## Files created next to the executable
`w64_config.ini` (settings), `w64_launcher.ini` (launcher state and cheats), `wipeout64_pak.bin` (save), `setup_log.txt` (full log of the launcher setup, overwritten on every setup run), plus `crash_log.txt` / `hang_log.txt` only after a crash or hang (F12 writes a thread and game-scheduler dump to `hang_log.txt` by hand; it is also written automatically when the game stops responding).

## License
MIT for the code in this repository (see [LICENSE](LICENSE) and [THIRD_PARTY.md](THIRD_PARTY.md)).
