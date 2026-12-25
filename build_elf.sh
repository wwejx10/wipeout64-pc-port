#!/usr/bin/env bash
# Uruchom w WSL w katalogu z: baserom.z64, wipeout64.yaml, symbol_addrs.txt, Makefile, include/macro.inc
set -e
[ -f baserom.z64 ] || { echo "BRAK baserom.z64 w tym katalogu"; exit 1; }
case "$(sha1sum baserom.z64 | cut -d" " -f1)" in 54e4795aba4fc326f79d0703ffdb51a212dd4b5c) ;; *) echo "ZLY HASH ROMu"; exit 1;; esac
echo "SHA-1 ROMu (oczekiwany 54e4795aba4fc326f79d0703ffdb51a212dd4b5c):"
sha1sum baserom.z64
echo "== splat =="
python3 -m splat split wipeout64.yaml
# splat wymusza wyrownanie 16, a segment rodata_a zaczyna sie od 0x800004F4 - obnizamy do 4
sed -i 's/SUBALIGN(16)/SUBALIGN(4)/; s/ALIGN(\., 16)/ALIGN(., 1)/g' wipeout64.ld
# adresy ladowania (LMA) = dokladne pozycje w ROMie; N64Recomp buduje z nich obraz ROM i liczy offsety tablic skokow
python3 - <<'PYEOF'
import re
pos={"header":0x0,"ipl3":0x40,"boot":0x1000,"rodata_a":0x10F4,"idle":0x9840,"main":0x9850,"ucode_data":0x88910,"assets_audio":0x992F0,"assets_rest":0x3C0000}
t=open("wipeout64.ld").read()
for n,a in pos.items():
    t,c=re.subn(r"^(\s*)%s_ROM_START = __romPos;"%n, r"\1__romPos = 0x%X;\n\1%s_ROM_START = __romPos;"%(a,n), t, flags=re.M)
    assert c==1, n
open("wipeout64.ld","w").write(t)
PYEOF
echo "== pliki wygenerowane =="
ls asm | head; ls assets 2>/dev/null | head; ls *.ld
echo "== make =="
rm -rf build wipeout64.elf
make -f wipeout64.mk -j"$(nproc)"
echo "== gotowe =="
ls -la wipeout64.elf
mips-linux-gnu-readelf -S wipeout64.elf | head -30
mips-linux-gnu-nm wipeout64.elf | grep -c ' [Tt] ' | sed 's/^/funkcji w ELF: /'
