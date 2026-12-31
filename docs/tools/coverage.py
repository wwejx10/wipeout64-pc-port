# -*- coding: utf-8 -*-
"""Raport pokrycia dokumentacji funkcji. Uruchom z glownego folderu repozytorium:
    python3 docs/tools/coverage.py            # zapisuje docs/102_raport_pokrycia_funkcji.md
Dane: wipeout64.syms.toml (lista funkcji), docs/04_funkcje.md (opisy), pozostale docs/*.md (wzmianki o adresach)."""
import re, os, sys, collections
ROOT = os.getcwd()
DOCS = os.path.join(ROOT, 'docs')
OUT = os.path.join(DOCS, '102_raport_pokrycia_funkcji.md')
EXCLUDE_MENTION = {'03_zmienne.md', '04_funkcje.md', '05_napisy.md', '61_katalog_funkcji_bez_opisu.md', '102_raport_pokrycia_funkcji.md'}

funcs = {}   # addr -> (name, size)
for l in open(os.path.join(ROOT, 'wipeout64.syms.toml'), encoding='utf-8'):
    m = re.search(r'name = "([^"]+)", vram = 0x([0-9A-Fa-f]{8}), size = 0x([0-9A-Fa-f]+)', l)
    if m: funcs[int(m.group(2), 16)] = (m.group(1), int(m.group(3), 16))

rows = {}    # addr -> dict(name, calls_in, desc)
for l in open(os.path.join(DOCS, '04_funkcje.md'), encoding='utf-8'):
    if not re.match(r'\| [0-9A-F]{8} \|', l): continue
    c = [x.strip() for x in l.strip().strip('|').split('|')]
    rows[int(c[0], 16)] = dict(name=c[1], callers=c[6], desc=c[-1] if len(c) >= 9 else '')

mentions = collections.defaultdict(set)
addr_re = re.compile(r'(?<![0-9A-Fa-f])(?:func_|0x)?(8[0-9A-Fa-f]{7})(?![0-9A-Fa-f])')
for fn in sorted(os.listdir(DOCS)):
    if not fn.endswith('.md') or fn in EXCLUDE_MENTION: continue
    txt = open(os.path.join(DOCS, fn), encoding='utf-8').read()
    for m in addr_re.finditer(txt):
        a = int(m.group(1), 16)
        if a in funcs: mentions[a].add(fn.split('_')[0])

LIB_NAME = re.compile(r'^(os|__os|_?Ll|osAi|osPi|osSp|osVi|osDp|osCont|osMotor|osPfs|osEeprom|osJam|osCreate|osDestroy|osSet|osGet|osSend|osRecv|osStart|osStop|osYield|osInval|osWriteback|osVirtual|osPhys|__?(?:std|mem|str)|mem(?:cpy|set|cmp)|str(?:len|cpy|chr|cmp)|sprintf|printf|vsprintf|_Printf|_Litob|_Ldtob|sinf|cosf|sqrtf|__)', re.I)
def level(a):
    r = rows.get(a, {}); d = r.get('desc', '')
    head = d[:24]
    if '[V' in head: return 'V'
    if '[I' in head: return 'I'
    if mentions.get(a): return 'D'
    return 'N'
def is_lib(a):
    n = rows.get(a, {}).get('name', '') or funcs[a][0]
    return bool(n) and not n.startswith('func_') and bool(LIB_NAME.match(n))

LV = [('V', 'opis [V] w tabeli 04'), ('I', 'opis [I] w tabeli 04'), ('D', 'wymieniona w innych docs (bez znacznika w 04)'), ('N', 'tylko dane automatyczne')]
areas = [('gra', 'kod gry i narzędzia (0x80000000–0x8006FFFF)', lambda a: a < 0x80070000 and not is_lib(a)),
         ('sdk', 'obszar SDK/audio/pak (0x80070000–0x80087FFF) i nazwane funkcje libultra/libc', lambda a: a >= 0x80070000 or is_lib(a))]
stat = {k: {l: [0, 0] for l, _ in LV} for k, _, _ in areas}
lists = {k: {l: [] for l, _ in LV} for k, _, _ in areas}
for a, (n, sz) in sorted(funcs.items()):
    lv = level(a)
    for k, _, f in areas:
        if f(a):
            stat[k][lv][0] += 1; stat[k][lv][1] += sz; lists[k][lv].append(a); break

o = []
w = o.append
w('# 102. Raport pokrycia dokumentacji funkcji (generowany)\n')
w('Wygenerowano skryptem `docs/tools/coverage.py` z `wipeout64.syms.toml`, tabeli `04_funkcje.md` i adresów wymienionych w pozostałych docs. Skrypt można uruchomić ponownie (`python3 docs/tools/coverage.py` w katalogu głównym repozytorium) po każdej zmianie dokumentacji.\n')
w('## Jak czytać poziomy\nPoziomy to **miara dokumentacji, nie dowód poprawności**: „opis [V]” znaczy, że autor oznaczył opis w tabeli 04 jako odczytany z kodu; „wymieniona w innych docs” znaczy tylko, że adres funkcji występuje w tekście dokumentu analizy (może być tam ze znacznikiem [I] lub [?], albo jako element listy), a nie, że funkcja jest w pełni zrozumiana. „Tylko dane automatyczne” = parametry, wołane/wołające i zmienne z automatycznej analizy, bez opisu roli.\n')
tot = len(funcs); w('Funkcji w `wipeout64.syms.toml`: **%d** (w tabeli 04: %d).\n' % (tot, len(rows)))
for k, title, _ in areas:
    w('## %s\n' % title)
    w('| poziom | funkcji | bajtów kodu |\n|---|---:|---:|')
    n = sum(stat[k][l][0] for l, _ in LV); b = sum(stat[k][l][1] for l, _ in LV)
    for l, t in LV: w('| %s | %d (%.1f %%) | %d (%.1f %%) |' % (t, stat[k][l][0], 100.0 * stat[k][l][0] / max(n, 1), stat[k][l][1], 100.0 * stat[k][l][1] / max(b, 1)))
    w('| **razem** | %d | %d |\n' % (n, b))
w('## Funkcje kodu gry bez opisu roli (tylko dane automatyczne), od największych\n')
w('Adres, rozmiar w bajtach, liczba wołających (wg tabeli 04) i wzmianki w docs. To jest lista pracy do dokończenia analizy gry; funkcje SDK/libultra w tej liście nie występują.\n')
w('| adres | rozmiar | wołających | uwagi |\n|---|---:|---:|---|')
for a in sorted(lists['gra']['N'], key=lambda x: -funcs[x][1])[:150]:
    cal = rows.get(a, {}).get('callers', '')
    nc = len([x for x in cal.split(',') if x.strip()]) if cal and not cal.startswith('brak') else 0
    w('| %08X | %d | %d | %s |' % (a, funcs[a][1], nc, 'brak wołających (wskaźnik/tablica)' if (not nc) else ''))
rest = len(lists['gra']['N']) - 150
if rest > 0: w('\n… oraz %d mniejszych funkcji (pełna lista: uruchom skrypt z opcją `--all`).' % rest)
if '--all' in sys.argv:
    w('\n### Pełna lista (reszta)\n'); w(', '.join('%08X' % a for a in sorted(lists['gra']['N'], key=lambda x: -funcs[x][1])[150:]))
w('\n## Funkcje kodu gry wymienione tylko w docs (bez znacznika w 04)\n')
w('Adresy, które występują w dokumentach analizy, ale tabela 04 nie ma dla nich opisu ze znacznikiem [V]/[I]. Warto przejrzeć, czy w docs mają status [V] czy tylko [I]/[?]: ' + ', '.join('%08X' % a for a in lists['gra']['D'][:400]) + ('' if len(lists['gra']['D']) <= 400 else ' … (+%d)' % (len(lists['gra']['D']) - 400)) + '\n')
w('## Ograniczenia raportu\n- Wykrywa adresy początków funkcji (8 cyfr hex, także z przedrostkiem `func_`/`0x`); wzmianki o adresach wewnątrz funkcji lub o zakresach są pomijane.\n- Docs 03, 04, 05 i 61 nie liczą się jako wzmianki (to dane generowane lub katalog braków).\n- Rozpoznanie funkcji libultra/libc opiera się na nazwach z kolumny „nazwa” tabeli 04.\n')
open(OUT, 'w', encoding='utf-8', newline='').write('\n'.join(o) + '\n')
print('zapisano', OUT)
for k, title, _ in areas:
    print(k, {l: stat[k][l] for l, _ in LV})
