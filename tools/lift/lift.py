"""lift.py NAME...: the original's instructions as pseudo C, one line per store, call, branch or recorded variable, each with its source line.
A reading aid only: `match` decides. NAME is mangled or readable. $x is a value that comes from more than one place, tN a value used more than once, x@ the value
that x had before, MEMw(...) a place without a member. Virtual calls and methods are written as in C++. Taken over from the decompilation of Dakar 2 and taught C++."""
import bisect,os,re,struct,sys
HERE=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,os.path.dirname(HERE)); sys.path.insert(0,HERE)
import compare,show,demangle,program
import cpptypes as ctypes_
LO=HI=0; CODE=(0,0)                                          # where the variables and constants stand, and the code: use_program()
DIS=compare.disassembler()
HELPERS={'fptodp':('f12','(f64) %s'),'dptofp':('a0','(f32) %s'),'__floatdisf':('a0','(f32) %s'),'dpadd':('a0 a1','(%s + %s)'),'dpsub':('a0 a1','(%s - %s)'),'dpmul':('a0 a1','(%s * %s)'),
    'dpdiv':('a0 a1','(%s / %s)'),'fptoui':('f12','(u32) %s'),'dpcmp':('a0 a1','dpcmp(%s, %s)')}
REG=show.REG
TY=None
INT=('base','int',False);UINT=('base','int',True);FLT=('named','f32',('base','float',False));BYTE=('base','char',False)
def sx(w): return compare.sext(w)
_types={}
def use_program(P):
    """read this program's types, and where its parts stand"""
    global TY,LO,HI,CODE
    TY=_types.get(P.root) or _types.setdefault(P.root,ctypes_.Types(P.root))
    r=[x for _n,x in P.elf.list if x[2]&2 and x[3]]          # sections that are in memory
    code=[x for x in r if x[2]&4]; data=[x for x in r if not x[2]&4]
    CODE=(min(x[3] for x in code),max(x[3]+x[5] for x in code)); LO,HI=min(x[3] for x in data if x[3]>=CODE[1]),max([x[3]+x[5] for x in data]+[a+len(d) for a,d in getattr(P,'memory',{}).values()])
class V:
    """a value: linear form const+sum(coef*atom), or an atom"""
    __slots__=('c','terms','fl','id','m8','cond','src')
    def __init__(s,c=0,terms=(),fl=None): s.c=c; s.terms=list(terms); s.fl=fl; s.id=None; s.m8=None; s.cond=None; s.src=None
class A:
    __slots__=('s','p','t','sym','neg','key')
    def __init__(s,st,p=20,t=None,sym=False,neg=None): s.s=st; s.p=p; s.t=t; s.sym=sym; s.neg=neg
def K(c): return V(c)
def atom(st,p=20,t=None,sym=False,neg=None): return V(0,[(A(st,p,t,sym,neg),1)])
def add(a,b,sg=1):
    r=V((a.c or 0)+sg*(b.c or 0),a.terms)
    for x,k in b.terms:
        for i,(y,l) in enumerate(r.terms):
            if y is x or y.s==x.s:
                r.terms[i]=(y,l+sg*k); break
        else: r.terms.append((x,sg*k))
    r.terms=[(x,k) for x,k in r.terms if k]
    return r
def scale(a,n): return V(a.c*n,[(x,k*n) for x,k in a.terms])
def isk(a): return not a.terms and not a.fl
def s32(c):
    c&=0xffffffff
    return c-0x100000000 if c&0x80000000 else c

class Lift:
    def __init__(s,R,rec):
        s.R=R; s.rec=rec
        s.vars=sorted((int(v['address'],16),int(v['size']),v['name'],v['declaration'],v['file']) for v in R.vars)
        s.va=[v[0] for v in s.vars]
        s.funcs={f['name']:f for f in R.funcs}; s.protos={}
        s.plain={}
        for n,f in s.funcs.items():
            d=demangle.demangle(n); s.plain[n]=(d.cls,(('~' if d.kind=='destructor' else '')+d.cls.split('::')[-1] if d.kind in('constructor','destructor') else d.method)) if d else ('',n)
        s.slots={}                                           # class -> {entry of its virtual table: method}
        for v in s.vars:
            m=re.match(r'_vt\$\d+(\w+)$',v[2])
            if m:
                for k in range(1,v[1]//8):
                    p=struct.unpack('<I',R.elf.read(v[0]+8*k+4,4))[0]
                    if p: s.slots.setdefault(m[1],{})[k]=s.plain.get(R.name(p),('',R.name(p)))[1]
        lib=open(R.root+'/include/library.h',encoding='utf8').read()
        for m in re.finditer(r'^([a-z][^\n#;{}]*?\b(\w+)\(([^;{]*?)\));',lib,re.M|re.S):
            s.protos.setdefault(m.group(2),m.group(1).replace('\n',' '))
        s.pc={}; s.known={}
    def sym(s,a):
        if a==s.R.gp: return None
        i=bisect.bisect_right(s.va,a)-1
        if i>=0 and s.va[i]<=a<s.va[i]+max(s.vars[i][1],1):
            v=s.vars[i]; n,T=TY.parse(v[3]); return v[2],T or INT,a-v[0]
        return None
    def proto(s,name):
        if name in s.pc: return s.pc[name]
        f=s.funcs.get(name); p=f['prototype'] if f else s.protos.get(name)
        if not p: s.pc[name]=(None,None,False); return s.pc[name]
        cls,plain=s.plain.get(name,('',name)); full=(cls+'::' if cls else '')+plain
        at=p.rfind(full+'(') if full+'(' in p else p.index('(')-len(full)
        tail=p[at+len(full):].strip(); d=0
        for end,ch in enumerate(tail):
            d+=(ch=='(')-(ch==')')
            if not d: break
        m=re.match(r'()\((.*)\)$',tail[:end+1],re.S)
        head=p[:at].strip(); rest=tail[end+1:].replace('const','').strip()
        rt=TY.parse(head+(' x' if not rest else 'x'+rest))[1] if head else None     # rest: of a function that returns a pointer to an array
        ps=[];d=0;cur='';va=False
        for ch in m.group(2)+',':
            if ch==',' and d==0:
                c=cur.strip()
                if c=='...': va=True
                elif c and c!='void': ps.append(TY.parse(c))
                cur=''
            else:
                d+=(ch=='(')-(ch==')'); cur+=ch
        if cls and any(k=='par' and what[0]=='this' for _a,_j,k,what in s.rec.get(int(f['address'],16),())): ps.insert(0,('this',('ptr',('struct',cls.split('::')[-1]))))
        s.pc[name]=(rt,ps,va); return s.pc[name]
    def spell(s,name,T):
        s.known[name]=(name,T); return name
    # ---- rendering
    def lit(s,c):
        c=s32(c)
        return str(c) if -65536<c<10000 else hex(c&0xffffffff)
    def text_at(s,a):
        d=s.R.elf.read(a,4)
        if d is None or not (LO<=a<HI): return None
        o=b''
        while len(o)<200:
            ch=s.R.elf.read(a+len(o),1)
            if not ch or ch==b'\0': break
            o+=ch
        if o and all(32<=x<127 or x in(9,10,13) or x>=0xa0 for x in o) and len(o)>0: return '"'+o.decode('latin-1').replace('\n','\\n').replace('\r','\\r')+'"'
        return None
    def field(s,T,off,terms,size,want=None):
        """path inside type T at off with index terms -> (text, type)"""
        path=''
        for _ in range(12):
            R=TY.res(T); k=R[0]
            if k=='struct':
                mem,z,_a=TY.layout(R[1])
                if not terms and off==0 and size>4 and z==size and (want is None or want==T): return path,T
                if not terms and off==0 and size==0 and path:
                    if want is not None and TY.res(want)==R: return path,T
                    if want is None and mem and TY.res(mem[0][2])[0]!='struct': return path,T
                best=None
                for o,n,t,mz in mem:
                    if o<=off<o+max(mz,1):
                        if best is None or (size and mz>=size and TY.res(t)[0]!='struct' and (TY.res(best[2])[0]=='struct' or TY.size(best[2])<size)): best=(o,n,t)
                if best is None and mem:                        # an open array at the end
                    o,n,t,mz=mem[-1]
                    if off>=o: best=(o,n,t)
                if best is None: return None
                o,n,t=best; off-=o
                if n: path+='.'+n
                T=t; continue
            if k=='arr':
                if not terms and off==0 and size==0: return path,T
                ez=TY.size(R[1])
                if ez==0: return None
                ix=[];rest=[]
                for a,c in terms:
                    if c%ez==0: ix.append((a,c//ez))
                    else: rest.append((a,c))
                if rest and ez>=8 and TY.res(R[1])[0]=='struct':      # an index that was multiplied before: x is a multiple of the size, G_Objects[x/10608]
                    n=off//ez; path+='[%s/%d%s]'%(s.r(V(0,rest),13),ez,(' + %d'%n if n>0 else ' - %d'%-n if n else '')) if not ix else '[%s + %s/%d]'%(s.r(V(n,ix),12),s.r(V(0,rest),13),ez)
                    off-=n*ez; terms=[]; T=R[1]; continue
                n=off//ez
                iv=V(n,ix); path+='['+s.r(iv,0)+']'; off-=n*ez; terms=rest; T=R[1]; continue
            break
        if off or terms: return None
        return path,T
    def addr(s,v,size,want=None):
        """a memory reference -> (text, type)"""
        v=s.symb(v)
        base=None
        for i,(a,k) in enumerate(v.terms):
            if k==1 and a.t is not None and (a.sym or TY.res(a.t)[0] in('ptr','arr')):
                if base is None or a.sym: base=i
        if base is None:
            for i,(a,k) in enumerate(v.terms):
                if k==1 and re.match(r'^[$\w]+$',a.s): base=i
        if base is not None:
            a=v.terms[base][0]; rest=v.terms[:base]+v.terms[base+1:]
            if a.sym:
                f=s.field(a.t,v.c,rest,size,want)
                if f: return a.s+f[0],f[1]
            elif a.t is not None and TY.res(a.t)[0] in('ptr','arr'):
                T=TY.res(a.t)[1]; z=TY.size(T)
                nm=a.s if a.p>=19 else '('+a.s+')'
                if TY.res(T)[0]!='struct' or rest or (v.c<0 or v.c>=z>0):
                    f=s.field(('arr',T,1),v.c,rest,size,want)
                    if f:
                        t=f[0]
                        if t.startswith('[0]'): t=t[3:]; t=('->'+t[1:] if t.startswith('.') else ('*'+nm if not t else nm+'[0]'+t)) ; return ((nm+t) if t.startswith('->') else t),f[1]
                        return nm+t,f[1]
                f=s.field(T,v.c,rest,size,want)
                if f:
                    t=f[0]
                    return (nm+'->'+t[1:] if t.startswith('.') else ('*'+nm if not t else nm+t)),f[1]
        t={1:'b',2:'h',4:'w',8:'d',16:'q'}.get(size,'')
        return 'MEM%s(%s)'%(t,s.r(v,0,None,True)),None
    def symb(s,v):
        """turn a constant in the data range into a symbol"""
        if any(a.sym for a,_k in v.terms): return v
        if LO<=v.c<HI:
            y=s.sym(v.c)
            if y: return V(y[2],[(A(y[0],20,y[1],True),1)]+v.terms)
        return v
    def r(s,v,p=0,want=None,raw=False):
        if v.fl is not None:
            t,q=v.fl; return t if q>=p else '('+t+')'
        if v.m8 is not None: return 'COPY(%s)'%s.addr(v.m8[0],v.m8[1])[0]
        if not v.terms:
            tx=s.text_at(v.c) if v.c>=LO else None
            y=s.sym(v.c) if LO<=v.c<HI else None
            if not y:
                if tx: return tx
                nm=s.R.name(v.c) if CODE[0]<=v.c<CODE[1] else None
                return '::'.join(x for x in s.plain.get(nm,('',nm)) if x) if nm and not nm.startswith('0x') else s.lit(v.c)
        v=s.symb(v)
        if len(v.terms)==1 and v.c==0 and v.terms[0][1]==1:
            a=v.terms[0][0]
            if a.sym: return a.s if TY.res(a.t)[0]=='arr' else '&'+a.s
            return a.s if a.p>=p else '('+a.s+')'
        if not raw and any(k==1 and (a.sym or a.t is not None and TY.res(a.t)[0] in('ptr','arr')) for a,k in v.terms):
            w=TY.res(want) if want else None
            t,T=s.addr(v,0,w[1] if w and w[0]=='ptr' else None)
            if not t.startswith('MEM'): return '&'+t if not(T and TY.res(T)[0]=='arr') else t
        o=''
        for a,k in v.terms:
            x=a.s if (a.p>=(13 if abs(k)!=1 else 12)) else '('+a.s+')'
            if a.sym: x='&'+x
            if abs(k)!=1: x+='*'+str(abs(k))
            o+=(' + ' if k>0 else ' - ')+x if o else ('' if k>0 else '-')+x
        if v.c: o+=(' + ' if v.c>0 else ' - ')+s.lit(abs(v.c))
        q=12 if v.c or len(v.terms)>1 else 13
        return o if q>=p else '('+o+')'
    def enumerator(s,name,c,t):
        """the constant of this enumeration, or t"""
        return TY.enum.get(name,{}).get(s32(c),t)
    def typ(s,v):
        if v.fl is not None: return FLT
        if len(v.terms)==1 and v.c==0 and v.terms[0][1]==1 and not v.terms[0][0].sym: return v.terms[0][0].t
        return None
    def bin(s,a,op,b,p,neg=None,t=INT):
        return atom('%s %s %s'%(s.r(a,p),op,s.r(b,p+1)),p,t,neg=neg)
    def f(s,t,p): v=V(); v.fl=(t,p); return v
    def flt(s,v):
        """a register's bits read as a float"""
        if isk(v):
            x=struct.unpack('<f',struct.pack('<I',v.c&0xffffffff))[0]
            return s.f('%.9g'%x+('' if '.' in '%.9g'%x or 'e' in '%.9g'%x else '.0')+'f',20)
        return v
    # ---- the function
    def run(s,f):
        R=s.R; s.fn=f; s.base=int(f['address'],16); size=int(f['size'])
        s.words=R.words(f); s.n=len(s.words); size=4*s.n
        s.o0=any(w in(0x03a0f021,0x03a0f02d) for w in s.words[:12])        # $fp is the frame: not optimised
        recs=s.rec.get(s.base,[]); s.inl={}
        s.lines={};stack=[];wait=[];s.scopes=[];params=[]
        own=len(s.proto(f['name'])[1] or ())
        for a,_j,kind,what in recs:
            if kind in('par','var') and what[0]=='__in_chrg': continue           # the compiler's own parameter of a destructor
            if kind=='line': s.lines.setdefault(a,[]).append(what)
            elif kind=='par': (params if len(params)<own else wait).append(what)
            elif kind=='var': wait.append(what)
            elif kind=='{': stack.append((a,wait)); wait=[]
            elif kind=='}' and stack:
                b,w=stack.pop(); s.scopes.append((b,a,len(stack),w))
        if not params:                                      # no records: the prototype has them
            params=[(n or 'a%d'%k,s.spell(n or 'a%d'%k,T),'-') for k,(n,T) in enumerate(s.proto(f['name'])[1] or ())]
        s.scopes.append((s.base,s.base+size,-1,params))
        s.slot={}
        s.frame=0
        for w in s.words[:30]:
            if w>>16==0x27bd and w&0x8000: s.frame=-sx(w); break
        s.regv=[];s.stkv=[]
        for b,e,d,vs in s.scopes:
            for n,decl,place in vs:
                nm,T=s.known.get(n) or TY.parse(decl); T=T or INT
                if place.startswith('$'): s.regv.append((d,b,e,place[1:],nm,T))
                elif place!='-':
                    try: o=int(place,16)
                    except ValueError: continue
                    s.stkv.append((d,b,e,o+s.frame,nm,T))
        s.regv.sort(key=lambda x:-x[0]); s.stkv.sort(key=lambda x:-x[0])
        lead={0};s.succ={};br={}
        i=0;tables={}
        for i,w in enumerate(s.words):
            op=w>>26
            if compare.is_branch(w): t=i+1+sx(w); lead|={t,i+2}; br[i]=('b',t)
            elif op==2: t=((w&0x3ffffff)<<2); t=(t-s.base)//4; lead|={i+2}; br[i]=('j',t); 
            elif op==0 and w&63==8:
                lead.add(i+2); br[i]=('jr',w>>21&31)
        # switch tables
        for i,(k,x) in br.items():
            if k=='jr' and x!=31:
                hi=lo=None
                regs={}
                tab=None
                for j in range(max(0,i-14),i):
                    w=s.words[j];op=w>>26
                    if op==15: regs[w>>16&31]=(w&0xffff)<<16
                    elif op==9 and (w>>21&31) in regs: regs[w>>16&31]=regs[w>>21&31]+sx(w)
                    elif op==0 and w&63==33 and ((w>>21&31) in regs or (w>>16&31) in regs): regs[w>>11&31]=regs.get(w>>21&31,regs.get(w>>16&31))
                    elif op==35 and (w>>21&31) in regs: tab=regs[w>>21&31]+sx(w)
                ts=[]
                while tab:
                    q=R.elf.read(tab+4*len(ts),4)
                    if not q: break
                    q=struct.unpack('<I',q)[0]
                    if s.base<=q<s.base+size and q%4==0: ts.append((q-s.base)//4)
                    else: break
                br[i]=('sw',ts); lead|=set(ts)
        lead={x for x in lead if 0<=x<s.n}
        L=sorted(lead); s.L=L; blk={b:(L[k+1] if k+1<len(L) else s.n) for k,b in enumerate(L)}
        s.blk=blk; s.br=br
        # a delay slot that is a target itself: keep simple
        succ={};pred={b:[] for b in L}
        for b,e in blk.items():
            o=[]
            j=next((i for i in range(b,e) if i in br),None)
            # find branch in the block
            if j is not None:
                k,x=br[j]; w=s.words[j]
                if k=='b':
                    unc=(w>>26==4 and (w>>16&0x3ff)==0)
                    o.append((x,'t'))
                    if not unc and j+2<s.n: o.append((j+2,'f'))
                elif k=='sw': o=[(t,'t') for t in dict.fromkeys(x)]
                elif k=='j' and 0<=x<s.n: o.append((x,'t'))
            elif e<s.n: o.append((e,'f'))
            succ[b]=o
            for t,_ in o:
                if t in pred: pred[t].append(b)
        s.succ=succ;s.pred=pred
        # registers written per block, liveness
        rt,ps,_va=s.proto(f['name']); s.rt=rt
        use={};df={}
        for b,e in blk.items():
            u=set();d=set()
            j=b
            for i in range(b,min(e+0,s.n)):
                ru,rd=s.ud(i)
                u|=ru-d; d|=rd
            use[b]=u;df[b]=d
        live={b:set() for b in L}
        ch=True
        while ch:
            ch=False
            for b in reversed(L):
                o=set()
                for t,_ in succ[b]: o|=live.get(t,set())
                n=use[b]|(o-df[b])
                if n!=live[b]: live[b]=n; ch=True
        s.live=live;s.df=df
        # what is a phi: registers written in a loop
        s.loopw={b:set() for b in L}
        for b in L:
            back=[p for p in pred[b] if p>=b]
            if back:
                m=max(back)
                for q in L:
                    if b<=q<=m: s.loopw[b]|=df[q]
        s.phis={b:set() for b in L}
        s.uses={}
        s.names=set(); s.objects={}; s.lastobj=None
        for _pass in range(3):
            s.last=_pass==2
            s.newuses={}
            s.out=[];s.go()
            s.uses=s.newuses
        s.show()
    def ud(s,i):
        """registers used and defined"""
        w=s.words[i];op=w>>26;rs,rt,rd,sa=w>>21&31,w>>16&31,w>>11&31,w>>6&31;fn=w&63
        F=lambda n:'f%d'%n
        G=lambda n:REG[n]
        if w==0: return set(),set()
        if op==0:
            if fn in(8,): 
                u={G(rs)}
                if rs==31 and s.rt and TY.res(s.rt)[0]!='base' or rs==31 and s.rt and TY.res(s.rt)[1] not in('void',):
                    u.add('f0' if TY.res(s.rt)[1]=='float' else 'v0')
                if rs==31 and not s.rt: u.add('v0')             # no prototype: it may return something
                return u,set()
            if fn==9: return {G(rs)},s.killed()
            if fn in(0,2,3,56,58,59,60,62,63): return {G(rt)},{G(rd)}
            if fn in(24,25,26,27): return {G(rs),G(rt)},({G(rd)} if fn<26 and rd else set())|{'lo','hi'}
            if fn==18: return {'lo'},{G(rd)}
            if fn==16: return {'hi'},{G(rd)}
            u={G(rs),G(rt)}
            if fn in(10,11): u.add(G(rd))
            return u,{G(rd)}
        if op==3:
            nm=s.R.name((w&0x3ffffff)<<2); rt_,ps,va=s.proto(nm)
            u=set()
            if ps:
                a=0;ff=0
                for n,T in ps:
                    if TY.res(T)[0]=='base' and TY.res(T)[1]=='float': u.add('f%d'%(12+ff)); ff+=1
                    else: u.add(G(4+a)); a+=1
                if va: u|={G(x) for x in range(4+a,12)}
            return u,s.killed()
        if op==2: return set(),set()
        if op in(4,5,20,21): return {G(rs),G(rt)},set()
        if op in(6,7,22,23,1): return {G(rs)},set()
        if op in(8,9,10,11,12,13,14,24,25): return {G(rs)},{G(rt)}
        if op==15: return set(),{G(rt)}
        if op==17:
            if rs==0: return {F(rd)},{G(rt)}
            if rs==4: return {G(rt)},{F(rd)}
            if rs==8: return {'fcc'},set()
            if rs in(2,6): return set(),set()
            if rs==20: return {F(rd)},{F(sa)}
            if fn in(48,50,52,54): return {F(rd),F(rt)},{'fcc'}
            if fn==4: return {F(rt)},{F(sa)}
            if fn in(24,25,26,30,31): return {F(rd),F(rt)},{'acc'}
            if fn in(5,6,7,36): return {F(rd)},{F(sa)}
            return {F(rd),F(rt)},{F(sa)}
        if op==28: return {G(rs),G(rt),'lo'},{G(rd),'lo','hi'}
        if op in(26,27): return {G(rs),G(rt)},{G(rt)}
        if op in(32,33,34,35,36,37,38,39,55,30): return {G(rs)},{G(rt)}
        if op in(40,41,43,63,31,44,45): return {G(rs),G(rt)},set()
        if op==49: return {G(rs)},{F(rt)}
        if op==57: return {G(rs),F(rt)},set()
        if op in(54,62): return {G(rs)},set()
        return set(),set()
    def killed(s):
        return set('at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 t8 t9 lo hi fcc acc'.split())|{'f%d'%i for i in range(20)}
    def var(s,reg,i,v=None):
        a=s.base+4*i; c=[]
        for d,b,e,r_,n,T in s.regv:
            if r_==reg and b<=a<e: c.append((n,T))
        if not c: return None
        if v is None: return c[0]
        t=s.r(v)
        for n,T in c:
            if n==t: return n,T
        vt=s.typ(v)
        def kind(T):
            R=TY.res(T)
            if R[0] in('ptr','arr'): return 'p'
            if R[0]=='base' and R[1]=='float': return 'f'
            return 'i'
        def ok(T):
            if isk(v):
                if kind(T)=='f': return reg[0]=='f'
                if kind(T)=='i': return not LO<=v.c<HI
                if v.c==0: return True
                if not LO<=v.c<HI: return False
            if vt is None:
                q=s.symb(v)
                pt=any(x.sym or x.t is not None and kind(x.t)=='p' for x,k in q.terms)
                if not pt: return kind(T)!='p'
                if kind(T)!='p': return False
                y,u=s.addr(q,0,TY.res(T)[1])
                if u is None: return y.startswith('MEM') and False
                u=TY.res(u); w=TY.res(TY.res(T)[1])
                if u[0]=='arr' and w[0]!='arr': u=TY.res(u[1])
                return u==w or w[0]=='base' and u[0]=='base' and u[1]==w[1] or w[0]=='base' and w[1] in('void','char') or u[0] in('ptr','enum') and w[0]==u[0]
            if kind(T)!=kind(vt): return False
            if kind(T)=='p':
                x,y=TY.res(TY.res(T)[1]),TY.res(TY.res(vt)[1])
                return x==y or x[0]=='base' or y[0]=='base'
            return True
        if isk(v) and v.c==0: c.sort(key=lambda x:kind(x[1])=='p')
        for n,T in c:
            if ok(T): return n,T
        return None
    def stk(s,off,i):
        a=s.base+4*i; best=None
        for d,b,e,o,n,T in s.stkv:
            if o<=off<o+max(TY.size(T) if T else 4,4):
                if b<=a<e: return n,T,off-o
                if best is None or abs(b-a)<best[3]: best=(n,T,off-o,abs(b-a))
        return best[:3] if best else None
    def go(s):
        s.st_out={}
        done=set()
        for b in s.L:
            ps=s.pred[b]; st={}
            fw=[p for p in ps if p<b and (p,b) in s.st_out]
            back=[p for p in ps if p>=b]
            if b==0:
                st={}
                for bb,ee,d,vs in s.scopes:
                    if d==-1:
                        a=0;ff=0
                        for n,decl,place in vs:
                            nm,T=s.known.get(n) or TY.parse(decl); rr=TY.res(T)
                            if rr==('base','float',False): st['f%d'%(12+ff)]=atom(nm,20,T); ff+=1
                            else: st[REG[4+a]]=atom(nm,20,T); a+=1
                fl=[st]
            else: fl=[s.st_out[(p,b)] for p in fw]
            if not fl: fl=[{}]
            keys=set().union(*fl); cur={}
            for k in keys:
                vs=[x.get(k) for x in fl]
                same=all(v is not None and (v is vs[0] or s.r(v)==s.r(vs[0])) for v in vs)
                if k in s.loopw[b] or not same:
                    if k in s.live[b]: s.phis[b].add(k)
                    v=s.phi(k,b,vs)
                else: v=vs[0]
                cur[k]=v
            for k in s.live[b]:
                if k not in cur: cur[k]=s.phi(k,b)
            if not fw and b!=0 and not back: s.emit(b,'// not reached from above')
            s.block(b,cur)
    def phi(s,k,b,vs=()):
        v=s.var(k,b) or s.var(k,b+1)
        if v: return atom(v[0],20,v[1])
        return atom('$'+k,20,FLT if k[0]=='f' and k[1:].isdigit() else s.common(vs))
    def common(s,vs):
        T=None
        for v in vs:
            if v is None or isk(v): continue
            u=s.typ(v)
            if u is None and v.fl is None and v.m8 is None:
                q=s.symb(v)
                if any(k==1 and (a.sym or a.t is not None and TY.res(a.t)[0] in('ptr','arr')) for a,k in q.terms):
                    y,w=s.addr(q,0); u=('ptr',w) if w else None
            if u is None: return None
            if T is not None and TY.res(T)!=TY.res(u): return None
            T=u
        return T
    def place(s,i):
        a=s.base+4*i
        while a>s.base and a not in s.lines: a-=4
        l=s.lines.get(a)
        if not l: return ''
        ln,h=l[-1]
        nm=next((n for x,y,n in s.inl.get(h or s.fn['file'],[]) if x<=ln<=y),'')
        if h: return '%s:%d %s'%(os.path.basename(h),ln,nm)
        return '%d'%ln+(' '+nm if nm else '')
    def emit(s,i,t): s.out.append((i,s.place(i),t))
    def ref(s,v):
        """count the uses of values"""
        if v is not None and v.id is not None: s.newuses[v.id]=s.newuses.get(v.id,0)+1
        return v
    def set(s,st,reg,v,i):
        if reg=='zero' or reg=='fp' and s.o0 or reg=='sp': return
        if s.words[i]>>26==15: st[reg]=v; return
        x=s.var(reg,i,v) or (s.var(reg,i+1,v) if i+1<s.n else None)
        simple=isk(v) or len(v.terms)==1 and v.c==0 and re.match(r'^[$\w]+$',v.terms[0][0].s) or v.m8 is not None
        if x and reg not in('ra','sp'):
            t=s.r(v,0,x[1])
            if t!=x[0]: s.old(st,x[0])
            if t!=x[0]: s.emit(i,'%s = %s'%(x[0],t if not(isk(v) and TY.res(x[1])[0]=='base' and TY.res(x[1])[1]=='float') else s.r(s.flt(v))))
            st[reg]=atom(x[0],20,x[1]); return
        if not simple:
            v2=V(v.c,v.terms,v.fl); v2.cond=v.cond; v=v2
            v.id=i
            t=s.r(v)
            if s.uses.get(i,0)>1 and len(t)>14 and not t.startswith('&'):
                nm='t%x'%(s.base+4*i&0xffff)
                s.emit(i,'%s = %s'%(nm,t)); T=s.typ(v)
                v=atom(nm,20,T)
        st[reg]=v
    def old(s,st,name):
        """name gets another value: what still uses the old one says name@"""
        pat=re.compile(r'(?<![\w.>$@])'+re.escape(name)+r'(?![\w@])')
        seen={}
        for k,v in list(st.items()):
            if v is None or k=='fcc' and False: continue
            q=v.fl[0] if v.fl else None
            if v.fl:
                if pat.search(q): n=V(); n.fl=(pat.sub(name+'@',q),v.fl[1]); n.id=v.id; st[k]=n
            elif v.m8 is None and any(pat.search(a.s) for a,_k in v.terms):
                n=V(v.c,[(A(pat.sub(name+'@',a.s),a.p,a.t,a.sym),kk) if not a.sym and pat.search(a.s) else (a,kk) for a,kk in v.terms]); n.id=v.id; n.cond=pat.sub(name+'@',v.cond) if v.cond else None; st[k]=n
    def block(s,b,st):
        e=s.blk[b]; i=b
        while i<e:
            if i in s.br:
                k,x=s.br[i]; w=s.words[i]
                cond=None
                if k=='b': cond=s.cond(w,st)
                likely=k=='b' and (w>>26 in(20,21,22,23) or w>>26==17 and w>>17&1 or w>>26==1 and (w>>17&1))
                sw=st.get(REG[w>>21&31]) if k=='sw' else None
                outs=s.succ[b]
                if k=='jr' and x==31 or k=='j' and not 0<=x<s.n:
                    if i+1<s.n: s.ins(i+1,st)
                    s.flush(b,None,st,i)
                    v=None
                    T=TY.res(s.rt) if s.rt else None
                    if k=='j': s.emit(i,'tailcall '+(s.R.name(s.base+4*x) or hex(s.base+4*x)))
                    elif T and T!=('base','void',False):
                        v=st.get('f0' if T==('base','float',False) else 'v0')
                        s.emit(i,'return '+(s.r(s.ref(v)) if v else '?'))
                    elif not s.rt and st.get('v0'): s.emit(i,'return '+s.r(s.ref(st['v0']))+'      // what $v0 has here; whether the function returns anything isn\'t known')
                    else: s.emit(i,'return')
                    i+=2; continue
                if likely:
                    st2=dict(st); n0=len(s.out); 
                    if i+1<s.n: s.ins(i+1,st2)
                    s.flush(b,x,st2,i)
                    ex=s.out[n0:]; del s.out[n0:]
                    s.emit(i,'if (%s) {%s goto %s }'%(cond,' '.join((t if isinstance(t,str) else t[4] if len(t)>4 else 'copy 8 bytes: &%s = &%s'%(s.r(t[1]),s.r(t[2])))+';' for _i,_p,t in ex),s.lab(x)))
                    s.st_out[(b,x)]=st2
                    for t,kk in outs:
                        if kk=='f': s.flush(b,t,st,i); s.st_out[(b,t)]=st
                else:
                    if i+1<s.n: s.ins(i+1,st)
                    ft=[t for t,kk in outs if kk=='f']
                    s.flush(b,x if k!='sw' else None,st,i,[t for t,_ in outs])
                    if k=='sw': s.emit(i,'switch: '+s.r(sw)+' -> '+' '.join('%d:%s'%(n,s.lab(t)) for n,t in enumerate(x)))
                    elif cond=='1': s.emit(i,'goto '+s.lab(x))
                    else: s.emit(i,'if (%s) goto %s'%(cond,s.lab(x)))
                    for t,_ in outs: s.st_out[(b,t)]=dict(st)
                i+=2; continue
            s.ins(i,st); i+=1
        if not any(j in s.br for j in range(b,e)):
            for t,_ in s.succ[b]:
                s.flush(b,t,st,e-1); s.st_out[(b,t)]=st
    def lab(s,x): return 'L%x'%(s.base+4*x&0xfffff)
    def flush(s,b,t,st,i,many=None):
        for x in (many or [t]):
            if x is None: continue
            for k in sorted(s.phis.get(x,())):
                v=st.get(k)
                nm='$'+k; vv=s.var(k,x) or s.var(k,x+1)
                if vv: nm=vv[0]
                if v is None or s.r(v)==nm: continue
                t_=s.r(s.ref(v))
                if nm[0]=='$' and k in('ra',): continue
                s.old(st,nm); s.emit(i,'%s = %s'%(nm,t_)); st[k]=atom(nm,20,(vv[1] if vv else s.typ(v)))
    def cond(s,w,st):
        op=w>>26;rs,rt=w>>21&31,w>>16&31
        g=lambda n: K(0) if n==0 else s.ref(st.get(REG[n],atom('?'+REG[n])))
        if op==17:
            c=st.get('fcc'); s.ref(c)
            if c is None: return '?fcc'
            return s.r(c) if rt&1 else c.cond
        if op==1: return s.r(g(rs),9)+(' >= 0' if rt&1 else ' < 0')
        o={4:'==',5:'!=',6:'<=',7:'>'}[op&~16 if op>=20 else op]
        a,b=g(rs),g(rt) if op&~16 in(4,5) else K(0)
        if op&~16 in(4,5):
            if rs==rt: return '1' if o=='==' else '0'
            if rs==0: a,b=b,a
            if isk(b) and b.c==0:
                if a.cond is not None: return a.cond if o=='==' else s.r(a)
                T=s.typ(a)
                if T and TY.res(T)[0]=='ptr': return ('!' if o=='==' else '')+s.r(a,14)
        t=s.r(b,10)
        T=s.typ(a)
        if T and TY.res(T)[0]=='enum' and isk(b): t=s.enumerator(TY.res(T)[1],b.c,t)
        return '%s %s %s'%(s.r(a,10),o,t)
    def ins(s,i,st):
        w=s.words[i];op=w>>26;rs,rt,rd,sa=w>>21&31,w>>16&31,w>>11&31,w>>6&31;fn=w&63
        if w==0: return
        for q in s.ud(i)[0]:
            if op!=3: s.ref(st.get(q))
        if rs==29 and op==57 and rt>=20 and s.r(st.get('f%d'%rt) or atom('$f')).startswith('$f') : return
        if rs==29 and op==49 and rt>=20 and not s.stk(sx(w),i): return
        def g(n): return K(0) if n==0 else st.get(REG[n]) or atom('?'+REG[n])
        def fr(n): return s.flt(st.get('f%d'%n) or atom('?f%d'%n))
        G=lambda n,v: s.set(st,REG[n],v,i)
        FS=lambda n,v: s.set(st,'f%d'%n,v,i)
        sp=lambda n: n==29
        def mem(n,off):
            if n==29 or n==30 and s.o0:
                q=s.stk(off,i)
                if q: return V(q[2],[(A(q[0],20,q[1],True),1)])
                q=s.slot.get(off,('sp_%x'%off,('base','int',False)))
                return V(0,[(A(q[0],20,q[1],True),1)])
            if n==28: return K(s.R.gp+off)
            return add(g(n),K(off))
        if op in(8,9,24,25):
            if rt==29: return
            if rs==29 or rs==30 and s.o0: G(rt,mem(29,sx(w)))
            elif rs==28: G(rt,K(s.R.gp+sx(w)))
            else: G(rt,add(g(rs),K(sx(w))))
        elif op==15: G(rt,K(s32((w&0xffff)<<16)))
        elif op==13 or op==12 or op==14:
            a=g(rs);k=w&0xffff
            if isk(a): G(rt,K(s32({13:a.c|k,12:a.c&k,14:a.c^k}[op])))
            elif op==14 and a.cond is not None and k==1: v=atom(a.cond,9,INT);v.cond=s.r(a);G(rt,v)
            else:
                if op==14: v=atom('%s ^ %s'%(s.r(a,6),s.lit(k)),6,INT); v.cond=None
                elif op==12: v=atom('%s & %s'%(s.r(a,7),hex(k)),7,INT)
                else: v=atom('%s | %s'%(s.r(a,5),hex(k)),5,INT)
                G(rt,v)
        elif op in(10,11):
            a=g(rs);k=sx(w)
            v=atom('%s < %s%s'%(s.r(a,10),s.lit(k),'u' if op==11 else ''),9,INT); v.cond='%s >= %s%s'%(s.r(a,10),s.lit(k),'u' if op==11 else '')
            if op==11 and k==1: v=atom('%s == 0'%s.r(a,9),8,INT); v.cond='%s != 0'%s.r(a,9)
            G(rt,v)
        elif op==0:
            a,b=g(rs) if rs!=29 and not(rs==30 and s.o0) else mem(29,0),g(rt)
            if fn in(33,45): 
                G(rd,add(a,b)) if a.fl is None and b.fl is None else G(rd,s.bin(a,'+',b,12))
            elif fn in(35,47): G(rd,add(a,b,-1))
            elif fn==0: G(rd,scale(b,1<<sa))
            elif fn in(2,3): G(rd,atom('%s >> %d%s'%(s.r(b,11),sa,'u' if fn==2 else ''),11,INT))
            elif fn in(4,6,7): G(rd,s.bin(b,'<<' if fn==4 else '>>',a,11))
            elif fn in(36,37,38,39):
                if fn==37 and rt==0: G(rd,a)
                else: G(rd,s.bin(a,{36:'&',37:'|',38:'^',39:'~|'}[fn],b,{36:7,37:5,38:6,39:5}[fn]))
            elif fn in(42,43):
                u='u' if fn==43 else ''
                if fn==43 and rs==0: v=atom('%s != 0'%s.r(b,9),8,INT); v.cond='%s == 0'%s.r(b,9)
                else: v=atom('%s <%s %s'%(s.r(a,10),u,s.r(b,10)),9,INT); v.cond='%s >=%s %s'%(s.r(a,10),u,s.r(b,10))
                G(rd,v)
            elif fn in(10,11):
                c=b; z=s.r(c,9)
                cc=(c.cond or z+' == 0') if fn==10 else (s.r(c) if c.cond else z+' != 0')
                old=st.get(REG[rd]) or atom('?'+REG[rd]); s.ref(old)
                G(rd,atom('%s ? %s : %s'%(cc,s.r(a,3),s.r(old,3)),2,s.typ(a) or s.typ(old)))
            elif fn in(24,25):
                if isk(b): v=scale(a,b.c)
                elif isk(a): v=scale(b,a.c)
                else: v=s.bin(a,'*',b,13)
                st['lo']=v
                if rd: G(rd,v)
            elif fn in(26,27):
                u='' if fn==26 else 'u'
                st['lo']=s.bin(a,'/'+u,b,13); st['hi']=s.bin(a,'%'+u,b,13)
            elif fn==18: G(rd,st.get('lo') or atom('?lo'))
            elif fn==16: G(rd,st.get('hi') or atom('?hi'))
            elif fn in(56,60,58,62,59,63):
                n=sa+(32 if fn in(60,62,63) else 0)
                if fn in(56,60): G(rd,atom('%s <<64 %d'%(s.r(b,11),n),11))
                else: G(rd,atom('%s >>64%s %d'%(s.r(b,11),'u' if fn in(58,62) else '',n),11))
            elif fn==9:
                v=a.src; s.lastobj=None
                if v is not None:                            # the class behind obj->_vptr[k].pfn
                    m=re.match(r'(.*)->_vptr\[\d+\]\.pfn$',s.r(a))
                    if m: s.lastobj=s.objects.get(m[1])
                s.call(i,'(*%s)'%s.r(a),st,None)
            elif fn==13: s.emit(i,'break %d'%(w>>16&0x3ff))
            elif fn in(17,19): st['hi' if fn==17 else 'lo']=a
            elif fn==15: pass
            else: s.emit(i,'?? op0 fn %d'%fn)
        elif op==28:
            if fn==0: G(rd,add(s.bin(g(rs),'*',g(rt),13) if not isk(g(rt)) else scale(g(rs),g(rt).c),st.get('lo') or K(0)))
            elif fn==41 and sa==18 and 0 in(rs,rt): G(rd,g(rs) if rt==0 else g(rt))      # por: a move of all 128 bits, of zero mostly
            else:
                s.emit(i,'ASM '+DIS(w,s.base+4*i))
                if rd: st[REG[rd]]=atom('$'+REG[rd])
        elif op==3:
            s.call(i,s.R.name((w&0x3ffffff)<<2),st,None)
        elif op in(32,33,35,36,37,39,55,30):
            z={32:1,33:2,35:4,36:1,37:2,39:4,55:8,30:16}[op]
            a=mem(rs,sx(w))
            if op==30 and rs==29:
                st[REG[rt]]=atom('saved'); return
            if op in(30,55):
                t,T=s.addr(a,z)
                if op==30 or T is None or TY.res(T)[0]!='base': v=V(); v.m8=(a,z); st[REG[rt]]=v; return
            y=s.symb(a)
            t,T=s.addr(a,z)
            if op==35 and T is None and len(y.terms)==1 and y.terms[0][0].sym is False and y.terms[0][1]==1: T=None
            v=atom(t,20 if not t.startswith('*') else 15,T); v.src=a if op==35 else None; G(rt,v)
            if t.endswith('->_vptr') or t.endswith('._vptr'):
                b=s.symb(a); B=next((x.t for x,k in b.terms if k==1 and x.t is not None),None)
                if B: s.objects[t[:-7]]=TY.res(B)[1] if TY.res(B)[0]=='ptr' else B
        elif op in(26,27):
            # ldl off+7 / ldr off
            off=sx(w)-(7 if op==26 else 0)
            v=V(); v.m8=(mem(rs,off),8); st[REG[rt]]=v
        elif op in(44,45,31,63) or op in(40,41,43):
            if op==44: 
                return                      # sdr has the lowest address and does the work
            z={40:1,41:2,43:4,63:8,31:16}.get(op,8)
            off=sx(w)
            if op==31 and rs==29 and (rt>=16): return
            v=g(rt)
            if (rs==29 or rs==30 and s.o0) and not s.stk(off,i): s.learn(off,v)
            a=mem(rs,off)
            if v.m8 is not None:
                s.out.append((i,s.place(i),('copy',a,v.m8[0],v.m8[1]))); return
            t,T=s.addr(a,z)
            tx=s.r(v)
            if T and isk(v):
                rr=TY.res(T)
                if rr[0]=='enum': tx=s.enumerator(rr[1],v.c,tx)
                if rr==('base','float',False): tx=s.r(s.flt(v))
                if rr[0]=='ptr' and v.c==0: tx='NULL'
            if v.src is not None and op==43: s.out.append((i,s.place(i),('copy',a,v.src,4,'%s = %s'%(t,tx)))); return
            s.emit(i,'%s = %s'%(t,tx))
        elif op==49:
            a=mem(rs,sx(w))
            if not s.symb(a).terms:
                q=s.R.elf.read(a.c,4); nm=s.sym(a.c)
                if q and not nm: FS(rt,s.f('%.9gf'%struct.unpack('<f',q)[0],20)); return
            t,T=s.addr(a,4); q=s.symb(a)
            FS(rt,s.f(t,20 if not t.startswith('*') else 15)) if True else None
        elif op==57:
            if rs==29 and rt>=20 and st.get('f%d'%rt) is None: return
            if (rs==29 or rs==30 and s.o0) and not s.stk(sx(w),i): s.learn(sx(w),fr(rt))
            a=mem(rs,sx(w)); t,T=s.addr(a,4)
            q=s.r(fr(rt)); s.emit(i,'%s = %s'%(t,q))
            if len(q)>14 and len(t)<len(q): st['f%d'%rt]=s.f(t,20)
        elif op==17:
            if rs==0: G(rt,st.get('f%d'%rd) or atom('?f%d'%rd))
            elif rs==4: st['f%d'%rd]=s.flt(g(rt)) if isk(g(rt)) else g(rt); 
            elif rs==4: pass
            elif rs==20 and fn==32: FS(sa,s.f('(f32) '+s.r(st.get('f%d'%rd) or atom('?'),14),14))
            elif rs==16:
                a,b=fr(rd),fr(rt)
                if fn in(0,1): FS(sa,s.f('%s %s %s'%(s.r(a,12),'+-'[fn],s.r(b,13)),12))
                elif fn in(2,3): FS(sa,s.f('%s %s %s'%(s.r(a,13),'*/'[fn-2],s.r(b,14)),13))
                elif fn==4: FS(sa,s.f('sqrtf(%s)'%s.r(b),20))
                elif fn==5: FS(sa,s.f('fabsf(%s)'%s.r(a),20))
                elif fn==6: FS(sa,a)
                elif fn==7: FS(sa,s.f('-'+s.r(a,14),14))
                elif fn==36: v=atom('(int) '+s.r(a,14),14,INT); st['f%d'%sa]=v
                elif fn in(40,41): FS(sa,s.f('%s(%s, %s)'%(('max','min')[fn-40],s.r(a),s.r(b)),20))
                elif fn in(50,52,54,48):
                    o={50:('==','!='),52:('<','>='),54:('<=','>'),48:('0&','0|')}[fn]
                    v=atom('%s %s %s'%(s.r(a,10),o[0],s.r(b,10)),9); v.cond='%s %s %s'%(s.r(a,10),o[1],s.r(b,10)); v.id='c%d'%i; st['fcc']=v
                else: s.emit(i,'?? fpu %d'%fn)
            else: s.emit(i,'?? cop1 %d'%rs)
        else:
            s.emit(i,'ASM '+DIS(w,s.base+4*i))
            if (op==18 and rs in(1,2) or op==16 and rs==0) and rt: st[REG[rt]]=atom('$'+REG[rt])
    def learn(s,off,v):
        """a value goes to a place on the stack that no record names"""
        t=v.terms[0][0] if len(v.terms)==1 and v.c==0 and v.terms[0][1]==1 and v.fl is None else None
        if v.fl is not None:
            nm=v.fl[0]; par=s.known.get(nm)
            s.slot.setdefault(off,(nm if par else 'sp_%x'%off,('base','float',False)))
        elif t is not None and not t.sym and t.t is not None:
            s.slot.setdefault(off,(t.s if t.s in s.known else 'sp_%x'%off,t.t))
    def call(s,i,nm,st,_):
        # the delay slot runs first
        s.nocall=True
        nx=s.words[i+1] if i+1<s.n else 0
        if nx and i+1 not in s.slotdone: s.ins(i+1,st); s.slotdone.add(i+1)
        if nm in HELPERS:                                    # calculations with double, which the compiler turns into calls
            how,form=HELPERS[nm]; g=lambda k: s.r(s.ref(st.get(k) or atom('?'+k)),14)
            t=form%tuple(s.r(s.flt(s.ref(st.get(k) or atom('?'+k))),14) if k[0]=='f' else g(k) for k in how.split())
            keep={k:v for k,v in st.items() if k not in s.killed()}; st.clear(); st.update(keep); s.fresh=set()
            if nm in('dptofp','__floatdisf'): st['f0']=s.f(t,14)
            else: st['v0']=atom(t,20 if nm=='fptodp' else 11)
            return
        rt,ps,va=s.proto(nm) if not nm.startswith('(') else (None,None,False)
        al=[]
        a=0;ff=0
        def arg(T):
            nonlocal a,ff
            rr=TY.res(T)
            if rr[0]=='base' and rr[1]=='float': v=st.get('f%d'%(12+ff)); ff+=1; v=s.flt(v) if v else None
            else: v=st.get(REG[4+a]); a+=1
            s.ref(v)
            if v is None: return '?'
            if isk(v) and rr[0]=='ptr' and v.c==0: return 'NULL'
            if isk(v) and rr[0]=='enum': return s.enumerator(rr[1],v.c,s.r(v))
            return s.r(v,0,T)
        if ps is None:
            al=['%s=%s'%(k,s.r(s.ref(st[k]))) for k in('a0','a1','a2','a3','t0','t1','f12','f13','f14') if k in st and (k in s.fresh)]
        else:
            al=[arg(T) for n,T in ps]
            if va:
                while a<8 and REG[4+a] in s.fresh and REG[4+a] in st: al.append(s.r(s.ref(st[REG[4+a]]))); a+=1
        cls,plain=s.plain.get(nm,('',nm))
        m=re.match(r'\(\*(.*)->_vptr\[(\d+)\]\.pfn\)$',nm)
        if cls and ps and ps[0][0]=='this' and al:
            o=al[0]; t='%s%s(%s)'%('' if o=='this' else o[1:]+'.' if re.match(r'&[\w.\[\]>-]+$',o) else (o if re.match(r'[\w.>\[\]$@-]+$',o) else '('+o+')')+'->',plain if o!='this' or s.plain[s.fn['name']][0]==cls else cls+'::'+plain,', '.join(al[1:]))
        elif cls: t='%s::%s(%s)'%(cls,plain,', '.join(al))
        elif m:
            k=int(m[2]); c=TY.res(s.lastobj)[1] if s.lastobj else ''
            t='%s->%s(%s)   // virtual, entry %d'%(m[1],s.slots.get(c,{}).get(k) or 'virtual_%d'%k,', '.join(al[1:]),k)
        else: t='%s(%s)'%(plain,', '.join(al))
        keep={k:v for k,v in st.items() if k not in s.killed()}
        st.clear(); st.update(keep)
        void=rt and TY.res(rt)==('base','void',False)
        if void: s.emit(i,t)
        else:
            nmr='r%x'%(s.base+4*i&0xffff)
            isf=rt and TY.res(rt)==('base','float',False)
            v=s.f(nmr,20) if isf else atom(nmr,20,rt)
            s.emit(i,'%s = %s'%(nmr,t))
            st['f0' if isf else 'v0']=v
        s.fresh=set()
    def show(s):
        tg={x for k,(q,x) in s.br.items() if q in('b','j')}|{t for k,(q,x) in s.br.items() if q=='sw' for t in x}
        print('// %s %s %s bytes  %s'%(s.fn['file'].split('/')[-1],s.fn['address'],s.fn['size'],s.fn['name']))
        print((s.fn['static']+' ' if s.fn['static'] else '')+s.fn['prototype'])
        # merge copies
        o=[];
        for i,p,t in s.out:
            if isinstance(t,tuple):
                _,d,sr,z=t[:4]
                if z==4 and not any(isinstance(x[2],list) and s.r(add(x[2][0],K(x[2][2])))==s.r(d) and s.r(add(x[2][1],K(x[2][2])))==s.r(sr) for x in o[-12:]): o.append((i,p,t[4])); continue
                hit=False
                for q in range(len(o)-1,max(-1,len(o)-12),-1):
                    if isinstance(o[q][2],list):
                        c=o[q][2]
                        if s.r(add(c[0],K(c[2])))==s.r(d) and s.r(add(c[1],K(c[2])))==s.r(sr): c[2]+=z; hit=True; break
                if not hit: o.append((i,p,[d,sr,z]))
            else: o.append((i,p,t))
        res=[]
        for i,p,t in o:
            if isinstance(t,list):
                d,sr,z=t
                a,b=s.addr(d,z)[0],s.addr(sr,z)[0]
                # with the four bytes behind it
                a12,b12=s.addr(d,z+4),s.addr(sr,z+4)
                if z%8: pass
                elif a12[1] is not None and TY.res(a12[1])[0]=='struct' and TY.size(a12[1])==z+4 or b12[1] is not None and TY.res(b12[1])[0]=='struct' and TY.size(b12[1])==z+4: a,b=a12[0],b12[0]; z+=4
                t='%s = %s  {%d}'%(a,b,z)
            res.append([i,p,t])
        # fold results of calls that the next line uses
        k=0
        while k<len(res):
            m=re.match(r'^(r[0-9a-f]{1,4}) = (.*)$',res[k][2])
            if m:
                pat=r'\b'+m.group(1)+r'\b'
                tot=sum(len(re.findall(pat,x[2])) for x in res)
                if tot==1: res[k][2]=m.group(2)
                elif tot==2 and k+1<len(res) and len(re.findall(pat,res[k+1][2]))==1 and not (res[k+1][0] in tg):
                    res[k+1][2]=re.sub(pat,lambda _:m.group(2),res[k+1][2]); 
                    if res[k+1][1]!=res[k][1]: res[k+1][1]=res[k][1]+'/'+res[k+1][1]
                    del res[k]; continue
            k+=1
        ev=[]
        for b,e,d,vs in s.scopes:
            if vs: ev.append(((b-s.base)//4,0,d,'{ '+'; '.join('%s %s'%(t,p) for n,t,p in vs) if d>=0 else '  ('+'; '.join('%s %s'%(t,p) for n,t,p in vs)+')'))
            if vs and d>=0: ev.append(((e-s.base)//4,-1,-d,'} '+vs[0][0]))
        ev+= [(t,1,0,s.lab(t)+':') for t in tg]
        ev.sort(key=lambda x:(x[0],x[1],x[2]))
        n=0;last=None
        for i,p,t in res:
            while n<len(ev) and ev[n][0]<=i: print(ev[n][3]); n+=1
            print('%s\t%s'%('' if p==last else p,re.sub(r'\bthis->(?=[A-Za-z_]\w*\b(?!\())','',t))); last=p
        for x in ev[n:]: print(x[3])
class L2(Lift):
    def run(s,f): s.slotdone=set(); s.fresh=set(); super().run(f)
    def go(s): s.slotdone=set(); s.fresh=set(); super().go()
    def ins(s,i,st):
        if i in s.slotdone: return
        if s.words[i]>>26 not in(3,): s.fresh|=s.ud(i)[1]
        super().ins(i,st)
def lifter(P):
    use_program(P); return L2(P,P.records())
if __name__=='__main__':
    P=program.there() if sys.argv[1:2]==['--sister'] else program.here()
    l=lifter(P)
    for a in sys.argv[1:]:
        found=[f for f in l.R.funcs if a==f['name'] or a in ('::'.join(x for x in l.plain[f['name']] if x),)]
        for f in found: l.run(f)
        if not found and a!='--sister': print('no such function:',a)
