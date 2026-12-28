#!/usr/bin/env bash
# Buduje TYLKO modul gry (build/libwipeout64_game.so) na Linuksie (Steam Deck / Ubuntu / Debian / Arch).
# Domyslnie uzywa clang (tak jak wersja Windows), czyli clang z systemu albo, gdy go brak, przenosnego clang
# z conda-forge (micromamba, pobierany do $TMPDIR/w64tools i usuwany po budowie).
# Uzycie: bash build_module_linux.sh [--gcc] [--keep-tools] [--system-only]
#   --gcc          uzyj gcc zamiast clang (system albo conda-forge)
#   --keep-tools   nie usuwaj pobranych narzedzi
#   --system-only  nie pobieraj niczego, tylko kompilator z systemu
# Wymaga wczesniejszej rekompilacji (folder RecompiledFuncs) i internetu przy pierwszym uzyciu.
set -e
cd "$(dirname "$(readlink -f "$0")")"
T="${TMPDIR:-/tmp}/w64tools"
OUT="$PWD/build_module"
KEEP=0; SYS_ONLY=0; USE_GCC=0
for a in "$@"; do
  [ "$a" = "--keep-tools" ] && KEEP=1
  [ "$a" = "--system-only" ] && SYS_ONLY=1
  [ "$a" = "--gcc" ] && USE_GCC=1
done

if [ "$USE_GCC" = 1 ]; then SYS_CC=gcc; SYS_CXX=g++; else SYS_CC=clang; SYS_CXX=clang++; fi

system_ok() {
  command -v cmake >/dev/null && command -v ninja >/dev/null || return 1
  command -v "$SYS_CC" >/dev/null && command -v "$SYS_CXX" >/dev/null || return 1
  printf '#include <string>\n#include <cstdint>\nint main(){return 0;}\n' | "$SYS_CXX" -x c++ - -o /dev/null 2>/dev/null || return 1
  printf '#include <stdint.h>\n#include <string.h>\nint main(){return 0;}\n' | "$SYS_CC" -x c - -o /dev/null 2>/dev/null || return 1
  return 0
}

CCOMP="$SYS_CC"; CXXCOMP="$SYS_CXX"
if system_ok; then
  echo "Uzywam kompilatora z systemu: $SYS_CXX"
else
  [ "$SYS_ONLY" = 1 ] && { echo "BLAD: brak $SYS_CXX (z cmake i ninja) w systemie."; exit 1; }
  echo "Brak $SYS_CXX w systemie - pobieram przenosne narzedzia (jednorazowo, kilkaset MB)..."
  mkdir -p "$T"
  if [ ! -x "$T/micromamba" ]; then
    curl -fL --retry 3 -o "$T/micromamba" https://github.com/mamba-org/micromamba-releases/releases/latest/download/micromamba-linux-64
    chmod +x "$T/micromamba"
  fi
  export MAMBA_ROOT_PREFIX="$T/root"
  if [ "$USE_GCC" = 1 ]; then PKGS="gcc_linux-64 gxx_linux-64"; PFX=x86_64-conda-linux-gnu-gcc; PFXX=x86_64-conda-linux-gnu-g++
  else PKGS="clang_linux-64 clangxx_linux-64"; PFX=x86_64-conda-linux-gnu-clang; PFXX=x86_64-conda-linux-gnu-clang++; fi
  if [ ! -x "$T/env/bin/cmake" ] || [ ! -x "$T/env/bin/$PFX" ]; then
    rm -rf "$T/env"
    "$T/micromamba" create -y -q -p "$T/env" -c conda-forge $PKGS cmake ninja
  fi
  export PATH="$T/env/bin:$PATH"
  CCOMP="$T/env/bin/$PFX"; CXXCOMP="$T/env/bin/$PFXX"
fi

rm -rf "$OUT"
cmake -S module -B "$OUT" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="$CCOMP" -DCMAKE_CXX_COMPILER="$CXXCOMP"
cmake --build "$OUT"
mkdir -p build
cp -f "$OUT/libwipeout64_game.so" build/libwipeout64_game.so
echo "Gotowe: build/libwipeout64_game.so"
if [ "$KEEP" = 0 ] && [ -d "$T" ]; then rm -rf "$T"; fi
exit 0
