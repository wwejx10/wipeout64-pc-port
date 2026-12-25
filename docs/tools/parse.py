import re,json,collections,sys
SRC="/mnt/user-data/uploads/wipeout 64/asm/code.s"
ins_re=re.compile(r'/\*\s*([0-9A-F]+)\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s*\*/\s+(\S+)\s*(.*)')
funcs=collections.OrderedDict(); cur=None
for line in open(SRC):
    if line.startswith('glabel '):
        cur=line.split()[1]; funcs[cur]={'name':cur,'ins':[],'labels':{}}; continue
    if cur is None: continue
    m=ins_re.search(line)
    if m:
        rom,addr,raw,mn,ops=m.groups()
        ops=ops.split('#')[0].strip()
        funcs[cur]['ins'].append((int(addr,16),mn,ops))
    elif line.startswith('.L') or re.match(r'^\w+:',line):
        pass
for f in funcs.values():
    f['addr']=f['ins'][0][0] if f['ins'] else 0
    f['size']=len(f['ins'])*4
json.dump({k:{'addr':v['addr'],'size':v['size'],'ins':v['ins']} for k,v in funcs.items()},open('funcs.json','w'))
print(len(funcs),sum(len(f['ins']) for f in funcs.values()))
