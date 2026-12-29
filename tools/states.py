#!/usr/bin/env python3
# Compares two logs of the test mode, for example of the retail program and of the port: which frames are the same, and what differs in the dumps.
# usage: tools/states.py <log> <log>   (exit code 1 if anything differs from zone 1 on)
import sys,re
def load(p):
    r={};d={};cur=None
    for l in open(p,errors='replace'):
        m=re.match(r'(\d+)\.(\d+) vars (\w+) objects (\d+) (\w+)(?: player (....) (\S+) (\S+) (\S+))?(?: random (\w+))?',l)
        if m: cur=(int(m[1]),int(m[2])); r[cur]=(m[3],m[4],m[5],tuple(map(float,m.group(7,8,9))) if m[7] else None,m[10])
        elif re.match(r"  \d+ ....",l): d.setdefault(cur,[]).append(l.split())
    return r,d
a,da=load(sys.argv[1]); b,db=load(sys.argv[2]); keys=[k for k in sorted(a) if k in b and k[0]>0]
for z in sorted({k[0] for k in keys}):
    ks=[k for k in keys if k[0]==z]; print('zone',z,'frames',len(ks),'of',sum(k[0]==z for k in a),sum(k[0]==z for k in b))
    print('  same objects:',sum(a[k][2]==b[k][2] for k in ks),' same vars:',sum(a[k][0]==b[k][0] for k in ks), ' first vars diff:',next((k for k in ks if a[k][0]!=b[k][0]),None),' first count diff:',next((k for k in ks if a[k][1]!=b[k][1]),None))
    print('  same random numbers:',sum(a[k][4]==b[k][4] for k in ks),' first diff:',next((k for k in ks if a[k][4]!=b[k][4]),None))
    last=0
    for k in ks:
        if a[k][3] and b[k][3]:
            e=max(abs(x-y) for x,y in zip(a[k][3],b[k][3]))
            if e>max(0.0015,last*4): print('  player apart by %.3f at'%e,k,a[k][3],b[k][3]); last=e
for k in da:
    if k in db:
        n=0
        for x,y in zip(da[k],db[k]):
            if x!=y:
                n+=1
                if n<=3: print(k,' '.join(x),'|',' '.join(y[2:]))
        if n: print(k,'objects that differ:',n,'of',len(da[k]))
sys.exit(any(a[k][:3]!=b[k][:3] for k in keys) or not keys)
