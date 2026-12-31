#!/usr/bin/env bash
# Naklada nasze poprawki na biblioteki RT64 i N64ModernRuntime (z port/Zelda64Recomp/lib). Bezpieczne do wielokrotnego uruchamiania.
# Uzycie (Linux, z glownego folderu repozytorium, po sklonowaniu Zelda64Recomp): bash apply_patches.sh
set -e
cd "$(dirname "$0")"
command -v git >/dev/null || { echo "Nie znaleziono git."; exit 1; }
apply() {
  dir="$PWD/port/Zelda64Recomp/lib/$1"; p="$PWD/patches/$2"
  [ -d "$dir" ] || { echo "Brak $dir - sklonuj: cd port && git clone --recursive https://github.com/Zelda64Recomp/Zelda64Recomp"; exit 1; }
  if git -C "$dir" apply --reverse --check --ignore-whitespace "$p" >/dev/null 2>&1; then echo "$1: poprawki juz nalozone"; return; fi
  git -C "$dir" apply --ignore-whitespace "$p" || { echo "$1: nie udalo sie nalozyc poprawki (inna wersja biblioteki?)"; exit 1; }
  echo "$1: nalozono"
}
# okna graczy na caly ekran: rt64_hud_okna.patch nakladany po rt64.patch (zmienia ten sam plik, wiec gdy jest nalozony, rt64.patch pomijamy)
if git -C "$PWD/port/Zelda64Recomp/lib/rt64" apply --reverse --check --ignore-whitespace "$PWD/patches/rt64_hud_okna.patch" >/dev/null 2>&1; then echo "rt64: poprawki juz nalozone"; else
  apply rt64 rt64.patch
  apply rt64 rt64_hud_okna.patch
fi
# kolejne poprawki dotykaja tych samych plikow, wiec gdy ostatnia (fps) jest nalozona, wczesniejsze pomijamy
if git -C "$PWD/port/Zelda64Recomp/lib/N64ModernRuntime" apply --reverse --check --ignore-whitespace "$PWD/patches/N64ModernRuntime_fps.patch" >/dev/null 2>&1; then echo "N64ModernRuntime: poprawki juz nalozone"; else
  apply N64ModernRuntime N64ModernRuntime.patch
  apply N64ModernRuntime N64ModernRuntime_komunikaty.patch
  apply N64ModernRuntime N64ModernRuntime_fps.patch
fi
echo "GOTOWE: poprawki RT64 i N64ModernRuntime nalozone."
