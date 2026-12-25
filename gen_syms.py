#!/usr/bin/env python3
"""Narzedzie dewelopera: z wipeout64.elf (po budowie splat) robi wipeout64.syms.toml (sekcja kodu + lista funkcji: nazwa, adres, rozmiar).
Plik zawiera tylko fakty o grze (adresy/rozmiary), zadnego kodu z ROM-u - mozna go trzymac w repo."""
from elftools.elf.elffile import ELFFile
e = ELFFile(open('wipeout64.elf', 'rb'))
st = e.get_section_by_name('.symtab')
VBASE, ROMBASE, VEND = 0x80000400, 0x1000, 0x80087D10
fs = sorted({(s['st_value'], s['st_size'], s.name) for s in st.iter_symbols()
             if s['st_info']['type'] == 'STT_FUNC' and s['st_size'] and VBASE <= s['st_value'] < VEND})
out = ['# Plik GENEROWANY przez gen_syms.py z wipeout64.elf (tylko adresy i rozmiary funkcji).',
       '[[section]]', 'name = ".text"', f'rom = 0x{ROMBASE:X}', f'vram = 0x{VBASE:X}', f'size = 0x{VEND-VBASE:X}', 'functions = [']
for a, sz, n in fs:
    out.append(f'    {{ name = "{n}", vram = 0x{a:08X}, size = 0x{sz:X} }},')
out.append(']')
open('wipeout64.syms.toml', 'w').write('\n'.join(out) + '\n')
print(len(fs), 'funkcji')
