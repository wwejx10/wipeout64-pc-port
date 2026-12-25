#!/usr/bin/env bash
# Rekompilacja mikrokodu audio (RSP) -> port/Wipeout64Recomp/rsp/aspMain.cpp. Uzycie (WSL, folder projektu): bash rsp.sh
set -u
RR="${RSPRECOMP:-}"   # sciezka do RSPRecomp(.exe); domyslnie tools/RSPRecomp.exe obok skryptu albo RSPRecomp z PATH
[ -f "$RR" ] || RR="$(cd "$(dirname "$0")" && pwd)/tools/RSPRecomp.exe"
[ -f "$RR" ] || RR="$(command -v RSPRecomp 2>/dev/null || command -v RSPRecomp.exe 2>/dev/null || true)"
[ -f "$RR" ] || { echo "Nie znaleziono RSPRecomp.exe: $RR (ustaw RSPRECOMP=sciezka)"; exit 1; }
D=port/Wipeout64Recomp/rsp
python3 - <<'PY'
d = open('baserom.z64', 'rb').read()
open('port/Wipeout64Recomp/rsp/asp_text.bin', 'wb').write(d[0x5730:0x5730 + 0xE20])
PY
rm -f "$D/aspMain.cpp"
( cd "$D" && "$RR" ./aspMain.toml ) > rsp.log 2>&1
rc=$?
if [ -s "$D/aspMain.cpp" ]; then echo "RSP audio: OK ($(wc -l < $D/aspMain.cpp) linii)"; else echo "RSP audio: BLAD (kod $rc)"; cat rsp.log | head -20; exit 1; fi
