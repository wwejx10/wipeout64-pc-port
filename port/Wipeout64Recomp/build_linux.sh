#!/usr/bin/env bash
# Budowanie Wipeout64Recompiled na Linuxie (Ubuntu/Debian).
# Uzycie: bash build_linux.sh   (z folderu port/Wipeout64Recomp)
set -e
cd "$(dirname "$0")"
if ! command -v ninja >/dev/null; then
  echo "Zainstaluj zaleznosci:"
  echo "sudo apt install clang lld cmake ninja-build pkg-config libsdl2-dev libvulkan-dev libfreetype-dev libx11-dev libxrandr-dev libgtk-3-dev libasound2-dev"
  exit 1
fi
mkdir -p build && cd build
CC=clang CXX=clang++ cmake -G Ninja -DCMAKE_BUILD_TYPE=Release ..
ninja
echo "Gotowe: $(pwd)/Wipeout64Recompiled (baserom.z64 polozyc obok pliku)"
