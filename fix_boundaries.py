#!/usr/bin/env python3
"""Poprawia granice funkcji w symbol_addrs.txt.

Kompilator gry (IDO) wstawia 1-3 instrukcje (np. wczytanie zmiennej globalnej) PRZED prologiem funkcji
(addiu $sp,$sp,-N). Splat/moje heurystyki uznawaly prolog za poczatek, wiec poczatek funkcji zostawal
w poprzednim symbolu (albo jako osobna 2-instrukcyjna "funkcja"). Skutek: funkcja po rekompilacji konczyla sie
po 2-3 instrukcjach.

Dla kazdego symbolu Y o prologu szukamy prawdziwego poczatku S:
  * S = pierwsza instrukcja po opoznieniu ostatniego skoku koncowego (jr/j/b/break) przed Y, z pominieciem nopow
  * jesli S < Y: symbol Y przenosimy na S; jesli S lezy dokladnie na istniejacym symbolu X (osobna male "funkcje"),
    to X jest wlasciwym wejsciem - usuwamy Y (nazwe libultra Y przenosimy na X).
Uzycie: python3 fix_boundaries.py [--apply]
"""
import struct, sys, re, os, shutil
import rabbitizer
from elftools.elf.elffile import ELFFile

APPLY = '--apply' in sys.argv
CODE_LO, CODE_HI = 0x80008C50, 0x80087D10

e = ELFFile(open('wipeout64.elf', 'rb'))
mem = {}
for s in e.iter_sections():
    if s['sh_type'] == 'SHT_PROGBITS' and s['sh_addr'] >= 0x80000000:
        d = s.data(); base = s['sh_addr']
        for i in range(0, len(d) - 3, 4):
            mem[base + i] = struct.unpack('>I', d[i:i + 4])[0]
st = e.get_section_by_name('.symtab')
funcs = sorted((s['st_value'], s['st_size'], s.name) for s in st.iter_symbols()
               if s['st_info']['type'] == 'STT_FUNC' and s['st_size'] > 0 and CODE_LO <= s['st_value'] < CODE_HI)
byaddr = {a: (sz, n) for a, sz, n in funcs}

toml = open('wipeout64.toml').read() if os.path.exists('wipeout64.toml') else ''
patched = set(int(x, 16) for x in re.findall(r'vram = 0x([0-9A-Fa-f]+)', toml))

dec = {a: rabbitizer.Instruction(w, vram=a) for a, w in mem.items() if CODE_LO <= a < CODE_HI}
def opname(a): return dec[a].getOpcodeName()
def terminal(a):
    n = opname(a)
    if n in ('jr', 'j', 'b', 'break'): return True
    if n in ('beq', 'beql'):
        return str(dec[a].disassemble()).split()[1:3] == ['$zero,', '$zero,']
    return False
def is_pad(a):  # nop albo zalatane smieci
    return mem[a] == 0 or a in patched
def is_prologue(a):
    return opname(a) == 'addiu' and 'sp, $sp, -' in str(dec[a].disassemble()).replace('$sp,', 'sp,', 1).replace('sp, $sp', 'sp, $sp')

# jal/j - cele (prawdziwe wejscia)
targets = set()
for a, i in dec.items():
    if opname(a) in ('jal', 'j'):
        targets.add(i.getInstrIndexAsVram())

actions = []  # (kind, Y, S/X, info)
sym_addrs = [a for a, _, _ in funcs]
for idx, (a, sz, name) in enumerate(funcs):
    if idx == 0: continue
    px, psz, pname = funcs[idx - 1]
    if px + psz != a: continue                 # nie przylegaja
    if a in targets and False: continue
    # czy poprzednik konczy sie poprawnie? (ostatni skok koncowy + opoznienie, potem tylko nopy/smieci)
    end = a
    T = None
    t = end - 8
    while t >= px:
        if terminal(t): T = t; break
        t -= 4
    if T is not None and all(is_pad(x) for x in range(T + 8, end, 4)):
        continue                                # poprzednik poprawny
    # poprzednik nie konczy sie poprawnie
    if px in targets and False: pass
    if T is None:
        # caly poprzednik to "przed-prolog" bez skoku koncowego -> scalic: usunac Y, Y nazwa (jesli libultra) -> X
        # Pomijamy: Y jest celem jal (wiec to prawdziwe wejscie, a X to smiec/slot opoznienia) albo X ma zalatane smieci.
        if a in targets: continue
        if any(px <= q < a for q in patched): continue
        actions.append(('merge', a, px, name, pname))
    else:
        S = T + 8
        while S < a and is_pad(S): S += 4
        if S < a:
            actions.append(('move', a, S, name, pname))
        # S == a : nic do roboty (np. tylko nopy)

print('=== PLAN: %d akcji (merge=%d, move=%d) ===' % (len(actions), sum(1 for x in actions if x[0]=='merge'), sum(1 for x in actions if x[0]=='move')))
for k, y, s, yn, xn in actions:
    pre = ''
    if k == 'merge':
        px = s
        pre = ' [' + ' ; '.join(str(dec[q].disassemble()).split('#')[0].strip() for q in range(px, y, 4)) + ']'
    print('%-5s Y=%08X %-20s -> %08X (poprzednik %s)%s' % (k, y, yn, s, xn, pre[:150]))

if not APPLY:
    sys.exit(0)

lines = open('symbol_addrs.txt', encoding='utf-8').read().split('\n')
shutil.copy('symbol_addrs.txt', 'symbol_addrs.txt.bak6')
def parse(line):
    m = re.match(r'\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$', line)
    return (m.group(1), int(m.group(2), 16), m.group(3)) if m else None
out = []
renames = {}   # adres Y -> (nowy adres, nowa nazwa)
for k, y, s, yn, xn in actions:
    renames[y] = (s, yn)
done = 0
for ln in lines:
    p = parse(ln)
    if not p: out.append(ln); continue
    name, addr, rest = p
    if addr in renames:
        news, yname = renames[addr]
        # nazwa funkcji: jesli Y mial nazwe libultra (nie func_XXXXXXXX), zachowaj ja na nowym adresie
        if yname.startswith('func_'):
            if any(x[0] == 'move' and x[1] == addr for x in actions):
                out.append('func_%08X = 0x%08X;%s' % (news, news, rest))
            # merge: po prostu usun
        else:
            out.append('%s = 0x%08X;%s' % (yname, news, rest))
        done += 1
        continue
    out.append(ln)
# symbole X scalane z nazwa libultra: usun stary symbol func_X (zastapiony nazwa Y)
named_at = {}
for k, y, s, yn, xn in actions:
    if k == 'merge' and not yn.startswith('func_'): named_at[s] = yn
final = []
for ln in out:
    p = parse(ln)
    if p and p[1] in named_at and p[0] != named_at[p[1]]:
        continue
    final.append(ln)
# duplikaty adresow (dwa symbole na jednym adresie)
seen = {}; res = []
for ln in final:
    p = parse(ln)
    if p:
        if p[1] in seen:
            # preferuj nazwe nie-func_
            j = seen[p[1]]
            q = parse(res[j])
            if q[0].startswith('func_') and not p[0].startswith('func_'): res[j] = ln
            continue
        seen[p[1]] = len(res)
    res.append(ln)
open('symbol_addrs.txt', 'w', encoding='utf-8').write('\n'.join(res))
print('zastosowano; kopia: symbol_addrs.txt.bak6; zmienionych symboli:', done)
