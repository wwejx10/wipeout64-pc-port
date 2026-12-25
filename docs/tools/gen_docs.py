# -*- coding: utf-8 -*-
import json,os,re,collections,shutil,io
import knowledge as K
db=json.load(open('db.json')); F=db['funcs']; G=db['globals']
strs=json.load(open('strings.json')); strrefs=json.load(open('strrefs.json'))
OUT='docs'; shutil.rmtree(OUT,ignore_errors=True); os.makedirs(OUT+'/pseudo_c'); os.makedirs(OUT+'/tools')
# names for lifter
names={}
for a,(n,d,c) in K.F.items(): names['func_%08X'%a]=n
for a,(n,t,d,c) in K.G.items(): names['D_%08X'%a]=n
json.dump(names,open('names.json','w'))
import importlib,lift; importlib.reload(lift)
anch=sorted(x[0] for x in K.MODULES)
def module(addr):
    m=anch[0]
    for a in anch:
        if a<=addr: m=a
        else: break
    return next(x for x in K.MODULES if x[0]==m)
def fname(n):
    a=F[n]['addr']
    return K.F.get(a,(n,))[0] if not n.startswith(('os','__os')) else n
def fdesc(n):
    return K.F.get(F[n]['addr'],(None,None,None))
def auto_desc(n):
    f=F[n]; parts=[]
    ss=[s for a,s in strrefs.get(n,[]) if not s.startswith(('$Rev',))][:3]
    if ss: parts.append('używa napisów: '+' / '.join(repr(x[:28]) for x in ss))
    sz=f['size']//4
    if sz<=12 and not f['calls']: parts.append('mała funkcja liściowa')
    elif not f['calls']: parts.append('funkcja liściowa')
    if f['fpops']>8: parts.append('liczy na floatach')
    if f['jumptable']: parts.append('zawiera switch (tablica skoków)')
    if f['branches']>60: parts.append('rozbudowana logika warunkowa')
    if not f['callers'] and f['calls'] is not None: parts.append('brak bezpośrednich wywołań: wołana przez wskaźnik (tablica funkcji/obiekt) lub z wątku')
    return '; '.join(parts)
rows=[]; bymod=collections.defaultdict(list)
for n,f in sorted(F.items(),key=lambda kv:kv[1]['addr']):
    m=module(f['addr']); bymod[m[1]].append(n)
# --- pseudo C per module
cov=collections.Counter()
for mname,fl in bymod.items():
    safe=re.sub(r'[^\w.\-+]','_',mname)
    with open(f'{OUT}/pseudo_c/{safe}.c','w',encoding='utf-8') as fo:
        fo.write(f'// Moduł: {mname}\n// Pseudo-kod C wygenerowany automatycznie z asemblera (nie jest kompilowalny).\n// Legenda: v0 = wynik, a0..a3 = argumenty, stack[x] = zmienna lokalna, *(p+x) = pole struktury, L_xxxx = etykieta skoku.\n\n')
        for n in fl:
            f=F[n]; nm_,desc,conf=fdesc(n)
            fo.write('// '+'='*70+'\n')
            fo.write(f'// {f["addr"]:08X}  {nm_ or n}   (oryg. {n})\n')
            if desc: fo.write('// OPIS ['+conf+']: '+desc+'\n')
            fo.write(f'// rozmiar={f["size"]//4} instr, parametry={f["args"]}{" + float" if f["fargs"] else ""}, zwraca={"tak" if f["ret"] else "nie"}, ramka stosu={f["stack"]} B\n')
            if f['callers']: fo.write('// wołana przez: '+', '.join(names.get(c,c) for c in f['callers'][:10])+('...' if len(f['callers'])>10 else '')+'\n')
            try:
                lines=lift.lift(n)
                for a,l in lines: fo.write((f'{a:08X}  ' if a else ' '*10)+l+'\n')
            except Exception as e: fo.write(f'// BŁĄD liftu: {e}\n')
            fo.write('\n')
# --- funkcje.md  (tabela per modul)
known=sum(1 for n in F if F[n]['addr'] in K.F)
with open(f'{OUT}/04_funkcje.md','w',encoding='utf-8') as fo:
    fo.write('# Funkcje (wszystkie %d)\n\nLegenda pewności opisu: **V** = przeczytane w kodzie, **I** = wywnioskowane (napisy/graf wywołań/zmienne), brak = tylko dane automatyczne.\n"parametry" = ile z a0..a3 funkcja faktycznie czyta, "zwraca" = czy zapisuje v0 przed powrotem i wołający go używają.\n\n'%len(F))
    for m in K.MODULES:
        fl=bymod.get(m[1])
        if not fl: continue
        fo.write(f'\n## {m[1]} ({m[0]:08X}) – {m[2]}\n\n| adres | nazwa | instr | par. | zw. | woła | wołana z | zmienne (R/W) | opis |\n|---|---|---|---|---|---|---|---|---|\n')
        for n in fl:
            f=F[n]; nm_,desc,conf=fdesc(n)
            callees=sorted({names.get(c,c.replace('func_','')) for c in f['calls']})
            g=collections.OrderedDict()
            for s,k,t in f['globals']:
                if k=='addr': continue
                nn=names.get(s,s.replace('D_','')); g.setdefault(nn,set()).add(k)
            gs=', '.join(f"{k}:{''.join(sorted(v))}" for k,v in list(g.items())[:6])
            d=(f'[{conf}] {desc}' if desc else auto_desc(n)).replace('|','/').replace('\n',' ')
            callers=[names.get(c,c.replace('func_','')) for c in f['callers']]
            fo.write(f"| {f['addr']:08X} | {nm_ or ''} | {f['size']//4} | {f['args']}{'f' if f['fargs'] else ''} | {'T' if f['ret'] else '-'} | {', '.join(callees[:8])}{'…' if len(callees)>8 else ''} | {', '.join(callers[:4])}{'…' if len(callers)>4 else ''} | {gs} | {d} |\n")
# --- zmienne
def gtype(types):
    t=collections.Counter(types)
    m={'w':'u32/ptr','h':'s16','hu':'u16','b':'s8','bu':'u8','f':'f32','df':'f64','d':'u64','addr':'adres struktury/tablicy'}
    return '/'.join(m.get(k,k) for k,_ in t.most_common(3))
def region(a):
    if a<0x80000000: return '?'
    if a<0x80008C40: return 'rodata (napisy, tablice skoków)'
    if 0x80087FD0<=a<0x80090000: return 'dane mikrokodów RSP'
    if a<0x800A0000: return '.data'
    if a<0x800F0000: return '.bss'
    return '.bss (wysoko)'
with open(f'{OUT}/03_zmienne.md','w',encoding='utf-8') as fo:
    fo.write('# Zmienne globalne\n\nWszystkie symbole `D_xxxxxxxx` używane bezpośrednio (lui+lw/sw) przez kod: typ wywnioskowany z szerokości dostępów. Struktury dostępne przez wskaźnik (np. statki) opisuje `02_struktury.md`.\n\n')
    fo.write('## Nazwane (pewność V/I)\n\n| adres | nazwa | typ | opis | pewn. |\n|---|---|---|---|---|\n')
    for a,(n,t,d,c) in sorted(K.G.items()): fo.write(f'| {a:08X} | {n} | {t} | {d} | {c} |\n')
    fo.write('\n## Wszystkie zmienne (R = liczba odczytów, W = zapisów)\n\n| adres | nazwa | typ | R | W | obszar | funkcje czytające | funkcje zapisujące |\n|---|---|---|---|---|---|---|---|\n')
    for s,v in sorted(G.items()):
        a=int(s[2:],16) if re.fullmatch(r'D_[0-9A-F]{8}',s) else 0
        r=v['r']; w=v['w']
        rn=[names.get(x,x.replace('func_','')) for x in list(r)[:5]]; wn=[names.get(x,x.replace('func_','')) for x in list(w)[:5]]
        fo.write(f"| {s[2:]} | {names.get(s,'')} | {gtype(v['types'])} | {sum(r.values())} | {sum(w.values())} | {region(a)} | {', '.join(rn)} | {', '.join(wn)} |\n")
# --- napisy
with open(f'{OUT}/05_napisy.md','w',encoding='utf-8') as fo:
    fo.write('# Napisy z ROM i funkcje, które ich używają\n\n| adres | napis | użyty w |\n|---|---|---|\n')
    users=collections.defaultdict(list)
    for n,lst in strrefs.items():
        for a,s in lst: users[a].append(names.get(n,n))
    for a,s in strs:
        if a in users: fo.write(f"| {a:08X} | {s[:80].replace('|','/')!r} | {', '.join(sorted(set(users[a]))[:4])} |\n")
# --- nazwy sugerowane
with open(f'{OUT}/names_suggested.txt','w') as fo:
    fo.write('// Sugerowane nazwy (NIE zastosowane w symbol_addrs.txt). Format jak symbol_addrs.\n')
    for a,(n,d,c) in sorted(K.F.items()): fo.write(f'{n} = 0x{a:08X}; // type:func  [{c}]\n')
    for a,(n,t,d,c) in sorted(K.G.items()): fo.write(f'{n} = 0x{a:08X}; // [{c}] {t}\n')
# --- modules
with open(f'{OUT}/03_moduly.md','w',encoding='utf-8') as fo:
    fo.write('# Moduły (oryginalne pliki źródłowe)\n\nNazwy plików pochodzą z napisów assert/błędów w ROM (np. `Race.c`, `hud.c`, `frontend.c`). Granice to zakresy adresów (kompilator układał funkcje plik po pliku).\n\n| od | moduł | funkcji | opis |\n|---|---|---|---|\n')
    for m in K.MODULES:
        fo.write(f'| {m[0]:08X} | {m[1]} | {len(bymod.get(m[1],[]))} | {m[2]} |\n')
json.dump({'funcs':{n:{**F[n],'name':fname(n),'module':module(F[n]['addr'])[1]} for n in F},'globals':G},open(f'{OUT}/db.json','w'))
for f in ('parse.py','analyze.py','lift.py','gen_docs.py','knowledge.py'): shutil.copy(f,f'{OUT}/tools/{f}')
print('known',known,'of',len(F)); print(len(G),'globals')
