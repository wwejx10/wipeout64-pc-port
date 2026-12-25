#!/usr/bin/env python3
"""Poprawki wygenerowanego przez N64Recomp kodu C, ktore nie kompiluja sie w clang-cl:
 1) '0 = MEM_*(...)' (odczyt do rejestru $zero)   -> '(void)MEM_*(...)'
 2) powtorna deklaracja 'gpr jr_addend_XXXXXXXX = 0;' w tej samej funkcji (slot opoznienia, ktory jest tez celem skoku)
    -> zwykle przypisanie.
3) menu GAME SELECT dostaje wpis EXIT, wiec strona OPTIONS (0x800927E4) jest przesuwana o jeden wpis (0x80092824) w libultra_stubs.cpp:
    poprawiamy adres strony w func_80052334 i func_80054878 (addiu ..., 0x27E4 po lui 0x8009).
4) DDIV(..., &lo, &hi) -> rzutowanie na int64_t* (ostrzezenie -Wpointer-sign).
Skrypt jest idempotentny - mozna go uruchamiac wielokrotnie."""
import re, glob, sys, os
d = sys.argv[1] if len(sys.argv) > 1 else 'RecompiledFuncs'
zero_re = re.compile(r'^(\s*)0 = (.+);\s*$')
decl_re = re.compile(r'^(\s*)gpr (jr_addend_[0-9A-Fa-f]+) = 0;\s*$')
n_zero = n_dup = n_page = n_ddiv = 0
page_re = re.compile(r'^(\s*ctx->r\d+ = ADD32\(ctx->r\d+, )0X27E4(\);)\s*$')
cur_fn = ''
for path in sorted(glob.glob(os.path.join(d, 'funcs_*.c'))):
    src = open(path, encoding='utf-8', newline='').read()
    out, seen, changed = [], set(), False
    for line in src.split('\n'):
        stripped = line.rstrip('\r')
        eol = line[len(stripped):]
        if stripped.startswith('RECOMP_FUNC '):
            seen = set()
            cur_fn = stripped
        mp = page_re.match(stripped)
        if mp and ('func_80052334(' in cur_fn or 'func_80054878(' in cur_fn):
            line = f'{mp.group(1)}0X2824{mp.group(2)}{eol}'; n_page += 1; changed = True; out.append(line); continue
        if stripped.lstrip().startswith('DDIV(') and stripped.rstrip().endswith('&lo, &hi);'):   # 4) DDIV oczekuje int64_t*, a lo/hi sa uint64_t (-Wpointer-sign)
            line = stripped.replace('&lo, &hi);', '(int64_t*)&lo, (int64_t*)&hi);') + eol; n_ddiv += 1; changed = True; out.append(line); continue
        m = zero_re.match(stripped)
        if m:
            line = f'{m.group(1)}(void)({m.group(2)});{eol}'; n_zero += 1; changed = True
        else:
            m = decl_re.match(stripped)
            if m:
                if m.group(2) in seen:
                    line = f'{m.group(1)}{m.group(2)} = 0;{eol}'; n_dup += 1; changed = True
                else:
                    seen.add(m.group(2))
        out.append(line)
    if changed:
        open(path, 'w', encoding='utf-8', newline='').write('\n'.join(out))
print(f'fix_generated: {n_zero} odczytow do $zero, {n_dup} powtorzonych deklaracji jr_addend, {n_page} adresow strony OPTIONS, {n_ddiv} wywolan DDIV')
