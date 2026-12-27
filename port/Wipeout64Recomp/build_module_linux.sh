#!/usr/bin/env bash
# Buduje TYLKO modul gry (build/libwipeout64_game.so) na Linuksie (Steam Deck / Ubuntu / Debian / Arch).
# Uzywa kompilatora z systemu (gcc lub clang + cmake + ninja), a jesli go brak, pobiera tymczasowo
# przenosne narzedzia (micromamba + conda-forge: gcc, cmake, ninja) do $TMPDIR/w64tools i po budowie je usuwa.
# Wymaga wczesniejszej rekompilacji (folder RecompiledFuncs) i internetu przy pierwszym uzyciu.
# Uzycie: bash build_module_linux.sh [--keep-tools] [--system-only]
set -e
cd "$(dirname "$(readlink -f "$0")")"
T="${TMPDIR:-/tmp}/w64tools"
OUT="$PWD/build_module"
KEEP=0; SYS_ONLY=0
for a in "$@"; do [ "$a" = "--keep-tools" ] && KEEP=1; [ "$a" = "--system-only" ] && SYS_ONLY=1; done

system_ok() {
  command -v cmake >/dev/null && command -v ninja >/dev/null || return 1
  local cxx="${CXX:-}"; [ -n "$cxx" ] || { command -v g++ >/dev/null && cxx=g++; } || true
  [ -n "$cxx" ] || { command -v clang++ >/dev/null && cxx=clang++; } || true
  [ -n "$cxx" ] || return 1
  printf '#include <string>\n#include <cstdint>\nint main(){return 0;}\n' | "$cxx" -x c++ - -o /dev/null 2>/dev/null || return 1
  printf '#include <stdint.h>\n#include <string.h>\nint main(){return 0;}\n' | "${CC:-$(command -v gcc || command -v clang)}" -x c - -o /dev/null 2>/dev/null || return 1
  return 0
}

CCOMP=""; CXXCOMP=""
if system_ok; then
  echo "Uzywam kompilatora z systemu."
else
  [ "$SYS_ONLY" = 1 ] && { echo "BLAD: brak kompilatora C/C++ z naglowkami (gcc/clang + cmake + ninja)."; exit 1; }
  echo "Brak kompilatora w systemie - pobieram przenosne narzedzia (jednorazowo, kilkaset MB)..."
  mkdir -p "$T"
  if [ ! -x "$T/micromamba" ]; then
    curl -fL --retry 3 -o "$T/micromamba" https://github.com/mamba-org/micromamba-releases/releases/latest/download/micromamba-linux-64
    chmod +x "$T/micromamba"
  fi
  export MAMBA_ROOT_PREFIX="$T/root"
  if [ ! -x "$T/env/bin/cmake" ]; then
    "$T/micromamba" create -y -q -p "$T/env" -c conda-forge gcc_linux-64 gxx_linux-64 cmake ninja
  fi
  export PATH="$T/env/bin:$PATH"
  CCOMP="$T/env/bin/x86_64-conda-linux-gnu-gcc"; CXXCOMP="$T/env/bin/x86_64-conda-linux-gnu-g++"
fi

ARGS=(-S module -B "$OUT" -G Ninja -DCMAKE_BUILD_TYPE=Release)
[ -n "$CCOMP" ] && ARGS+=(-DCMAKE_C_COMPILER="$CCOMP" -DCMAKE_CXX_COMPILER="$CXXCOMP")
cmake "${ARGS[@]}"
cmake --build "$OUT"
mkdir -p build
cp -f "$OUT/libwipeout64_game.so" build/libwipeout64_game.so
echo "Gotowe: build/libwipeout64_game.so"
if [ "$KEEP" = 0 ] && [ -d "$T" ]; then rm -rf "$T"; fi
exit 0
