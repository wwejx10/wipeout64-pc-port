# Third-party components

Not stored in this repository (clone them next to it, see README):
- **N64Recomp / RSPRecomp** (MIT) - static recompiler, https://github.com/N64Recomp/N64Recomp
- **N64ModernRuntime** (MIT) - runtime (librecomp, ultramodern)
- **RT64** (MIT) - N64 renderer, https://github.com/rt64/rt64
- **Zelda64Recomp** (repository that carries the `lib/` submodules used by the build)

Stored in `port/Wipeout64Recomp/third_party/`:
- **Dear ImGui 1.90.9** (MIT) - launcher UI. One line in `imgui_widgets.cpp` was initialised to silence a compiler warning.

Required at build/run time: SDL2 (zlib license), LLVM / llvm-mingw (Apache-2.0 with LLVM exceptions).
