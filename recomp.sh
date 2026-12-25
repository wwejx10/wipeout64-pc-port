#!/usr/bin/env bash
# Jedno polecenie: ELF -> konfiguracja -> N64Recomp. Uzycie (w WSL, w folderze projektu):
#   bash recomp.sh          # rekompilacja z ROM-u i wipeout64.syms.toml (bez ELF i splat)
#   bash recomp.sh --elf    # najpierw przebuduj ELF (splat) i odswiez wipeout64.syms.toml - po zmianie symbol_addrs.txt
set -u
NR="${N64RECOMP:-}"   # sciezka do N64Recomp(.exe); domyslnie tools/N64Recomp.exe obok skryptu albo N64Recomp z PATH
[ -f "$NR" ] || NR="$(cd "$(dirname "$0")" && pwd)/tools/N64Recomp.exe"
[ -f "$NR" ] || NR="$(command -v N64Recomp 2>/dev/null || command -v N64Recomp.exe 2>/dev/null || true)"
[ -f "$NR" ] || { echo "Nie znaleziono N64Recomp.exe: $NR (ustaw N64RECOMP=sciezka)"; exit 1; }
python3 -c "import rabbitizer" 2>/dev/null || pip install --break-system-packages rabbitizer >/dev/null
if [ "${1:-}" = "--elf" ]; then
  # Tylko po zmianie symbol_addrs.txt: splat -> ELF -> odswiezenie wipeout64.syms.toml (lista funkcji).
  python3 -c "import elftools" 2>/dev/null || pip install --break-system-packages pyelftools >/dev/null
  bash build_elf.sh > build.log 2>&1 || { echo "Budowa ELF nie powiodla sie, koniec build.log:"; tail -15 build.log; exit 1; }
  echo "ELF zbudowany: $(ls -la wipeout64.elf | awk '{print $5}') B"
  python3 gen_syms.py || exit 1
fi
bash rsp.sh || exit 5
for i in $(seq 1 60); do
  python3 gen_toml.py | tail -3
  rm -f RecompiledFuncs/funcs_*.c RecompiledFuncs/funcs.h RecompiledFuncs/lookup.cpp RecompiledFuncs/recomp_overlays.inl 2>/dev/null
  "$NR" wipeout64.toml > recomp.log 2>&1
  rc=$?
  n=$(ls RecompiledFuncs 2>/dev/null | wc -l)
  if grep -q "Error recompiling" recomp.log; then
    f=$(grep -o "Error recompiling [A-Za-z0-9_]*" recomp.log | head -1 | awk '{print $3}')
    a=$(printf '%d' 0x${f#func_} 2>/dev/null || echo 0)
    echo "[$i] BLAD w $f: $(grep -v 'Error\|Function count\|Working dir\|^$' recomp.log | head -2 | tr '\n' ' ')"
    if [ "$a" -ge $((0x80070000)) ]; then
      echo "$f" >> extra_stubs.txt; echo "     -> obszar libultra: dodaje do stubow i probuje dalej"; continue
    else
      echo; echo "STOP: blad w KODZIE GRY ($f) - tego nie wylaczam automatycznie. Pelny log: recomp.log"; cat recomp.log | head -20; exit 2
    fi
  elif [ $rc -ne 0 ]; then
    echo "[$i] N64Recomp zakonczyl sie bledem (kod $rc):"; head -20 recomp.log; exit 3
  else
    python3 fix_generated.py RecompiledFuncs
    echo; echo "SUKCES: wygenerowano $n plikow w RecompiledFuncs"; tail -3 recomp.log
    echo "Auto-wylaczone funkcje libultra (extra_stubs.txt): $(grep -c '^func_' extra_stubs.txt)"; exit 0
  fi
done
echo "Za duzo iteracji"; exit 4
