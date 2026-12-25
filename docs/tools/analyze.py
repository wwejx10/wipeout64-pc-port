import json,re,collections
d=json.load(open('funcs.json'))
byaddr={v['addr']:k for k,v in d.items()}
reg_re=re.compile(r'\$(\w+)')
LOAD={'lw':'w','lh':'h','lhu':'hu','lb':'b','lbu':'bu','ld':'d','lwc1':'f','ldc1':'df','lwl':'w','lwr':'w'}
STORE={'sw':'w','sh':'h','sb':'b','sd':'d','swc1':'f','sdc1':'df','swl':'w','swr':'w'}
ARGS=['a0','a1','a2','a3']
DB={}
G=collections.defaultdict(lambda:{'r':collections.Counter(),'w':collections.Counter(),'fr':set(),'fw':set(),'types':collections.Counter()})
CALLERS=collections.defaultdict(set)
def writes(mn,ops):
    r=reg_re.findall(ops)
    if not r: return None
    if mn in STORE or mn.startswith(('b','j','mt','mult','div','c.','nop')) and mn not in('jal','jalr'): return None
    if mn in('jal',): return 'ra'
    return r[0]
for name,f in d.items():
    ins=f['ins']; reads=set(); written=set(); argsused=set(); fargs=set(); fw=set()
    calls=[]; jalr=0; jt=0; gl=[]; consts=[]; loops=0; sp=0; retw=False; fpops=0
    labels=collections.Counter()
    for i,(a,mn,ops) in enumerate(ins):
        regs=reg_re.findall(ops)
        if i==0 and mn=='addiu' and regs[:2]==['sp','sp']:
            sp=-int(ops.split(',')[-1].strip(),0)
        # reads
        rd=[]
        if mn in STORE: rd=regs
        elif mn in LOAD: rd=regs[1:]
        elif mn in('lui','li'): rd=[]
        elif mn.startswith('b') or mn in('jr','jalr'): rd=regs
        else: rd=regs[1:]
        if mn in('jal',): rd=[]
        for r in rd:
            if r in ARGS and r not in written: argsused.add(r)
            if r in('f12','f14') and r not in fw: fargs.add(r)
        w=None
        if mn in LOAD and regs: w=regs[0]
        elif mn=='jal': 
            # call clobbers a/t/v regs
            for r in ('v0','v1','a0','a1','a2','a3','t0','t1','t2','t3','t4','t5','t6','t7','t8','t9','f0'): pass
        elif mn in STORE or mn.startswith('b') or mn in('j','jr','nop','mtc1','mthi','mtlo','sync') or mn.startswith('c.'): w=None
        elif regs: w=regs[0]
        if w: written.add(w)
        if mn.endswith(('.s','.d')) and not mn.startswith('c.'): fpops+=1
        if mn=='jal':
            t=ops.strip(); calls.append(t)
            CALLERS[t].add(name)
            for r in ('a0','a1','a2','a3'):
                pass
        elif mn=='jalr': jalr+=1
        elif mn=='jr' and regs and regs[0]!='ra': jt+=1
        m=re.search(r'%lo\((\w+)\)',ops)
        if m and (mn in LOAD or mn in STORE):
            s=m.group(1)
            t=(LOAD.get(mn) or STORE.get(mn))
            if mn in LOAD: G[s]['r'][name]+=1
            else: G[s]['w'][name]+=1
            G[s]['types'][t]+=1
            gl.append((s,'r' if mn in LOAD else 'w',t))
        elif m and mn in('addiu','ori'):
            gl.append((m.group(1),'addr','a'))
            G[m.group(1)]['types']['addr']+=1
        # const compares
        if mn in('slti','sltiu') :
            consts.append(ops.split(',')[-1].strip())
        if mn in('li',) or (mn=='addiu' and 'zero' in ops.split(',')[1] if ',' in ops else False):
            pass
        if mn.startswith('b') and '.L' in ops:
            tgt=ops.split(',')[-1].strip()
            labels[tgt]+=1
    # return value heuristic: v0 written in last 8 instrs before any jr ra
    ret=False
    for i,(a,mn,ops) in enumerate(ins):
        if mn=='jr' and ops.strip()=='$ra':
            for j in range(max(0,i-10),i+1):
                m2,o2=ins[j][1],ins[j][2]
                r=reg_re.findall(o2)
                if r and r[0] in('v0','v1','f0') and m2 not in STORE and not m2.startswith('b') and m2!='jal' and not(m2 in LOAD and '(sp)' in o2 and False):
                    if not (m2 in LOAD and r[0]=='v0' and '$sp' in o2 and False): ret=True
    # args contiguous
    na=0
    for r in ARGS:
        if r in argsused: na=ARGS.index(r)+1
    # loops: backward branches
    addrs={}
    # detect labels positions
    DB[name]={'addr':f['addr'],'size':f['size'],'stack':sp,'args':na,'fargs':sorted(fargs),'ret':ret,'calls':calls,'jalr':jalr,'jumptable':jt,
              'globals':gl,'slti':consts,'fpops':fpops,'branches':sum(labels.values())}
for k,v in DB.items():
    v['callers']=sorted(CALLERS.get(k,()))
# confirm return use: any caller reads v0 right after jal
use=collections.Counter(); tot=collections.Counter()
for name,f in d.items():
    ins=f['ins']
    for i,(a,mn,ops) in enumerate(ins):
        if mn=='jal':
            tgt=ops.strip(); tot[tgt]+=1
            for j in range(i+2,min(len(ins),i+8)):
                m2,o2=ins[j][1],ins[j][2]; r=reg_re.findall(o2)
                if 'v0' in (r[1:] if m2 not in STORE else r) and m2!='jal': use[tgt]+=1;break
                if r and r[0]=='v0' and m2 not in STORE: break
                if m2 in('jal','jr'): break
for k,v in DB.items(): v['retused']=use.get(k,0); v['ncallsites']=tot.get(k,0)
json.dump({'funcs':DB,'globals':{k:{'r':dict(v['r']),'w':dict(v['w']),'types':dict(v['types'])} for k,v in G.items()}},open('db.json','w'))
print(len(DB),len(G))
