import json,re,sys
d=json.load(open('funcs.json'))
db=json.load(open('db.json'))['funcs']
names=json.load(open('names.json')) if __import__('os').path.exists('names.json') else {}
R=re.compile(r'\$(\w+)')
LT={'lw':'u32','lh':'s16','lhu':'u16','lb':'s8','lbu':'u8','ld':'u64','lwc1':'f32','ldc1':'f64','lwl':'u32l','lwr':'u32r'}
ST={'sw':'u32','sh':'u16','sb':'u8','sd':'u64','swc1':'f32','sdc1':'f64','swl':'u32l','swr':'u32r'}
def nm(s): return names.get(s,s)
def sym(s):
    s=s.strip()
    m=re.match(r'%lo\((\w+)\)',s)
    return s
def parse_mem(ops):
    # "$rt, off($base)" or "$rt, %lo(sym)($base)"
    m=re.match(r'\$(\w+),\s*(.*)\(\$(\w+)\)$',ops)
    return m.group(1),m.group(2).strip(),m.group(3)
def lift(n,maxl=10000):
    f=d[n]; ins=f['ins']
    addr2i={a:i for i,(a,_,_) in enumerate(ins)}
    # find labels
    targets=set()
    for a,mn,ops in ins:
        if (mn.startswith('b') or mn in('j',)) and '.L' in ops:
            t=ops.split(',')[-1].strip()
            targets.add(t)
    # label name -> address mapping: .LXXXXXXXX
    def lab(t): return int(t[2:].split()[0],16) if t.startswith('.L') else None
    tgtaddrs={lab(t) for t in targets if lab(t)}
    wc={}
    for a_,mn_,ops_ in ins:
        if mn_ in ST or (mn_.startswith(('b','j','c.','mult','div','nop','mtc','sync','cache')) and mn_ not in('jal','jalr')): continue
        if mn_ in('jal','jalr'):
            for r_ in ('v0','v1','a0','a1','a2','a3','t0','t1','t2','t3','t4','t5','t6','t7','t8','t9'): wc[r_]=wc.get(r_,0)+9
            continue
        if mn_ in LT and '($sp)' in ops_: continue
        rr=R.findall(ops_)
        if rr: wc[rr[0]]=wc.get(rr[0],0)+1
    out=[]
    val={}
    tmpn=[0]
    def reset(): val.clear()
    def get(r):
        if r=='zero': return '0'
        return val.get(r,r)
    def setv(r,e):
        if r=='zero': return
        val[r]=e
    def mat(r,e):
        # materialize expr into a named temp
        out.append((None,f"{r} = {e};")); val[r]=r
    fcc=['?']
    i=0
    def step(a,mn,ops,delay=False):
        try: return step_(a,mn,ops,delay)
        except Exception as e:
            out.append((a,f'/* {mn} {ops} */'))
    def step_(a,mn,ops,delay=False):
        regs=R.findall(ops)
        if mn=='nop': return
        if mn in('lui',):
            m=re.match(r'\$(\w+),\s*%hi\((\w+)\)',ops)
            if m: setv(m.group(1),f"&{nm(m.group(2))}_hi"); return
            m=re.match(r'\$(\w+),\s*\((.*) >> 16\)',ops)
            if m: setv(m.group(1),f"({m.group(2)})&0xFFFF0000"); return
            m=re.match(r'\$(\w+),\s*(\S+)',ops)
            try: setv(m.group(1),hex(int(m.group(2),0)<<16)); 
            except: pass
            return
        if mn in('addiu','addi','ori','andi','xori','slti','sltiu','daddiu'):
            m=re.match(r'\$(\w+),\s*\$(\w+),\s*(.*)',ops); rd,rs,imm=m.groups()
            lo=re.match(r'%lo\((\w+)\)',imm.strip())
            if lo and get(rs).startswith('&') and get(rs).endswith('_hi'):
                setv(rd,'&'+nm(lo.group(1))); return
            mm=re.match(r'\(?(0x[0-9A-Fa-f]+) & 0xFFFF\)?',imm.strip())
            if mn=='ori' and mm: 
                a0=get(rs)
                if a0.endswith('&0xFFFF0000'):
                    setv(rd,hex(int(a0.split(')')[0][1:].split('>>')[0].strip('()'),0) if False else int(mm.group(1),0))); return
            op={'addiu':'+','addi':'+','daddiu':'+','ori':'|','andi':'&','xori':'^'}.get(mn)
            if mn in('slti','sltiu'):
                setv(rd,f"({get(rs)} < {imm})"); return
            if rs=='zero' and mn in('addiu','ori','addi'):
                try: setv(rd,str(int(imm,0)) if int(imm,0)<256 else hex(int(imm,0)&0xFFFFFFFF)); return
                except: pass
            e=f"{get(rs)} {op} {imm}"
            if rs=='sp' : e=f"sp+{imm}" if mn=='addiu' else e
            setv(rd,f"({e})" if rs!='sp' else e); return
        if mn in('addu','add','daddu','subu','sub','and','or','xor','nor','slt','sltu','sllv','srlv','srav','mult','multu','div','divu'):
            if mn in('mult','multu','div','divu'):
                fcc.append(None); val['_hilo']=(mn,get(regs[0]),get(regs[1])); return
            rd,rs,rt=regs[:3]
            op={'addu':'+','add':'+','daddu':'+','subu':'-','sub':'-','and':'&','or':'|','xor':'^','slt':'<','sltu':'<u','sllv':'<<','srlv':'>>','srav':'>>s'}.get(mn,'?')
            if mn=='nor': setv(rd,f"~({get(rs)} | {get(rt)})"); return
            if mn in('addu','or') and rt=='zero': setv(rd,get(rs)); return
            if mn in('addu','or') and rs=='zero': setv(rd,get(rt)); return
            setv(rd,f"({get(rs)} {op} {get(rt)})"); return
        if mn in('sll','srl','sra','dsll','dsrl','dsra','dsll32','dsra32'):
            rd,rt=regs[:2]; sa=ops.split(',')[-1].strip()
            if mn=='sll' and rd=='zero': return
            op={'sll':'<<','srl':'>>','sra':'>>s','dsll':'<<','dsrl':'>>','dsra':'>>s'}.get(mn,mn)
            setv(rd,f"({get(rt)} {op} {sa})"); return
        if mn in('mflo','mfhi'):
            h=val.get('_hilo'); 
            if h:
                op={'mult':'*','multu':'*','div':'/','divu':'/'}[h[0]]
                if mn=='mfhi': op='%' if h[0] in('div','divu') else '*hi'
                setv(regs[0],f"({h[1]} {op} {h[2]})")
            return
        if mn in LT:
            rt,off,base=parse_mem(ops)
            lo=re.match(r'%lo\((\w+)\)',off)
            b=get(base)
            if lo and b.endswith('_hi') and b.startswith('&'): ex=nm(lo.group(1))
            else:
                if off=='0': ex=f"*({b})" 
                else: ex=f"*({b}+{off})"
            if lo and b.endswith('_hi'): ex=nm(lo.group(1))
            if base=='sp': ex=f"stack[{off}]"
            out.append((a,f"{rt} = ({LT[mn]}) {ex};")); val[rt]=rt if not rt=='zero' else '0'
            if mn in('lwc1','ldc1'): val[rt]=rt
            return
        if mn in ST:
            rt,off,base=parse_mem(ops)
            lo=re.match(r'%lo\((\w+)\)',off); b=get(base)
            if lo and b.endswith('_hi') and b.startswith('&'): ex=nm(lo.group(1))
            elif base=='sp': ex=f"stack[{off}]"
            else: ex=f"*({b}+{off})" if off!='0' else f"*({b})"
            if base=='sp' and rt in('ra','s0','s1','s2','s3','s4','s5','s6','s7','s8','fp','gp'): return
            out.append((a,f"{ex} = ({ST[mn]}) {get(rt)};")); return
        if mn=='jal':
            t=ops.strip(); 
            k=db.get(t,{}).get('args',4)
            args=[get(r) for r in ('a0','a1','a2','a3')[:max(k,0)]]
            out.append((a,f"v0 = {nm(t)}({', '.join(args)});"))
            for r in ('v0','v1','a0','a1','a2','a3','t0','t1','t2','t3','t4','t5','t6','t7','t8','t9'): val[r]=r
            return
        if mn=='jalr':
            out.append((a,f"v0 = (*{get(regs[-1])})({get('a0')}, {get('a1')}, {get('a2')}, {get('a3')});"))
            for r in ('v0','v1','a0','a1','a2','a3','t0','t1','t2','t3','t4','t5','t6','t7','t8','t9'): val[r]=r
            return
        if mn=='mtc1': setv('f'+regs[1][1:],f"(float){get(regs[0])}"); return
        if mn=='mfc1': setv(regs[0],f"(int){get(regs[1])}"); return
        if mn in('add.s','sub.s','mul.s','div.s','add.d','sub.d','mul.d','div.d'):
            op={'add':'+','sub':'-','mul':'*','div':'/'}[mn[:3]]
            setv(regs[0],f"({get(regs[1])} {op} {get(regs[2])})"); return
        if mn in('mov.s','mov.d'): setv(regs[0],get(regs[1])); return
        if mn in('neg.s','neg.d'): setv(regs[0],f"-{get(regs[1])}"); return
        if mn in('abs.s','abs.d'): setv(regs[0],f"fabs({get(regs[1])})"); return
        if mn in('sqrt.s','sqrt.d'): setv(regs[0],f"sqrt({get(regs[1])})"); return
        if mn.startswith('cvt.') or mn.startswith('trunc.') or mn.startswith('round.') or mn.startswith('floor.') or mn.startswith('ceil.'):
            setv(regs[0],f"{mn.split('.')[0]}_{mn.split('.')[1]}({get(regs[1])})"); return
        if mn.startswith('c.'):
            c=mn.split('.')[1]; op={'lt':'<','le':'<=','eq':'==','ult':'<','ule':'<=','olt':'<','ole':'<=','un':'unordered'}.get(c,c)
            fcc[0]=f"{get(regs[0])} {op} {get(regs[1])}"; return
        if mn=='break': out.append((a,'break();')); return
        if mn=='syscall': out.append((a,'syscall();')); return
        if mn in('mtc0','mfc0','cache','sync'): out.append((a,f"{mn} {ops};")); return
        # unknown
        out.append((a,f"/* {mn} {ops} */"))
        if regs: val.pop(regs[0],None)
    while i<len(ins):
        a,mn,ops=ins[i]
        if a in tgtaddrs:
            out.append((None,f"L_{a:08X}:"))
            for k in [k for k,v in val.items() if not (wc.get(k,0)<=1 and isinstance(v,str) and (v.startswith('&') or re.fullmatch(r'-?(0x[0-9A-Fa-f]+|\d+)',v)))]: del val[k]
        if (mn.startswith('b') and mn not in('break',)) or mn in('j','jr'):
            delay=ins[i+1] if i+1<len(ins) else None
            likely=mn.endswith('l') and mn not in('bal',)
            regs=R.findall(ops)
            cond=None
            if mn=='j': 
                if delay: step(delay[0],delay[1],delay[2],True)
                t=ops.strip(); out.append((a,f"goto {t.replace('.L','L_')};")); i+=2; continue
            if mn=='jr':
                if delay: step(delay[0],delay[1],delay[2],True)
                if regs[0]=='ra': out.append((a,f"return {get('v0')};"))
                else: out.append((a,f"switch_jump({get(regs[0])});"))
                i+=2; continue
            if mn in('beq','beql'): cond=f"{get(regs[0])} == {get(regs[1])}" if regs[1]!='zero' else f"{get(regs[0])} == 0"
            elif mn in('bne','bnel'): cond=f"{get(regs[0])} != {get(regs[1])}" if regs[1]!='zero' else f"{get(regs[0])} != 0"
            elif mn in('beqz','beqzl'): cond=f"{get(regs[0])} == 0"
            elif mn in('bnez','bnezl'): cond=f"{get(regs[0])} != 0"
            elif mn in('blez','blezl'): cond=f"{get(regs[0])} <= 0"
            elif mn in('bgtz','bgtzl'): cond=f"{get(regs[0])} > 0"
            elif mn in('bltz','bltzl'): cond=f"{get(regs[0])} < 0"
            elif mn in('bgez','bgezl'): cond=f"{get(regs[0])} >= 0"
            elif mn in('bc1t','bc1tl'): cond=fcc[0]
            elif mn in('bc1f','bc1fl'): cond=f"!({fcc[0]})"
            elif mn=='b': cond='1'
            else: cond=f"?{mn}"
            t=ops.split(',')[-1].strip().replace('.L','L_')
            if delay and not likely: step(delay[0],delay[1],delay[2],True)
            if likely and delay:
                out.append((a,f"if ({cond}) {{")); step(delay[0],delay[1],delay[2],True); out.append((None,f"  goto {t}; }}"))
            else: out.append((a,f"if ({cond}) goto {t};"))
            i+=2; continue
        if mn in('jal','jalr') and i+1<len(ins):
            dl=ins[i+1]
            step(dl[0],dl[1],dl[2],True); step(a,mn,ops); i+=2; continue
        step(a,mn,ops); i+=1
    return out
if __name__=='__main__':
    n=sys.argv[1]
    if not n.startswith(('func_','os','__')): n='func_'+n.upper()
    f=db[n]
    print(f"// {n} size={f['size']} args={f['args']} stack={f['stack']} callers={[c for c in f['callers']][:8]}")
    for a,l in lift(n):
        print((f"{a:08X}  " if a else "          ")+l)
