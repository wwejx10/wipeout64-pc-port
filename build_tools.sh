#!/usr/bin/env bash
# Buduje N64Recomp i RSPRecomp ze zrodel i kopiuje je do tools/ (Linux).
# Uzycie (z glownego folderu repozytorium): bash build_tools.sh
# Wymaga: cmake, ninja, clang (lub gcc), git. Zrodla: port/Zelda64Recomp/lib/N64ModernRuntime/N64Recomp
set -e
cd "$(dirname "$0")"
SRC="$PWD/port/Zelda64Recomp/lib/N64ModernRuntime/N64Recomp"
[ -f "$SRC/CMakeLists.txt" ] || { echo "Brak $SRC - sklonuj: cd port && git clone --recursive https://github.com/Zelda64Recomp/Zelda64Recomp"; exit 1; }
for t in cmake ninja; do command -v $t >/dev/null || { echo "Brak $t (Ubuntu/Debian: sudo apt install cmake ninja-build clang)"; exit 1; }; done
CC="${CC:-$(command -v clang || command -v gcc)}" CXX="${CXX:-$(command -v clang++ || command -v g++)}" \
  cmake -S "$SRC" -B build_tools -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build_tools --target N64RecompCLI RSPRecomp
mkdir -p tools
cp build_tools/N64Recomp build_tools/RSPRecomp tools/
echo "GOTOWE: tools/N64Recomp, tools/RSPRecomp"
