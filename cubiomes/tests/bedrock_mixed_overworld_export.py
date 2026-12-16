"""Independent NumPy mixed Overworld surface integration oracle.

Explicit setup seeds, synthetic terrain and vanilla material parameters; never
calls the C library or claims captured-game/world-seed parity. Metadata Z*16+X,
blocks (X*16+Z)*128+Y, visit X then Z. Tokens match the named registry in C.
"""
from pathlib import Path
from collections import Counter
import numpy as np
from bedrock_temperature_simplex_export import states, sample as simplex, F
from bedrock_cave_body_export import initialize
from bedrock_climate_export import sample
from bedrock_legacy_mesa_noise_export import setup as legacy_setup

MASK=(1<<64)-1
HITS=Counter()


def permutations(seed):
    rng=np.random.RandomState(seed);result=[]
    for _ in range(5):
        for _ in range(3):rng.randint(0,2**32,dtype=np.uint32)
        p=list(range(256))
        for i in range(256):
            j=i+int(rng.randint(0,2**32,dtype=np.uint32))%(256-i)
            p[i],p[j]=p[j],p[i]
        result.append(p*2)
    return result


def octave(ps,x,z):
    v,f=F(0),F(1)
    for p in ps:
        v=F(v+F(simplex(p,F(x*f),F(z*f))/f));f=F(f*F(.5))
    return v


def bands(seed):
    rng=np.random.RandomState(seed)
    def word():return int(rng.randint(0,2**32,dtype=np.uint32))
    b=[16]*192;i=0
    while i<192:
        i+=word()%5+1
        if i<192:b[i]=1
        i+=1
    for color,base in ((4,1),(12,2),(14,1)):
        for _ in range(word()%10+6):
            width=word()%3+base;start=word()%192
            for j in range(start,min(192,start+width)):b[j]=color
    count=word()%7+9;i=0
    for _ in range(count):
        if i>=192:break
        b[i]=0
        if i>1 and word()&(1<<27):b[i-1]=8
        if i+1<192 and word()&(1<<27):b[i+1]=8
        i+=word()%16+4
    return b


def terrain(n,kind,order_case=False):
    top=60+(n*7)%64
    if order_case:top={49:90,81:93,64:80,66:80}.get(n,top)
    b=[2 if y<=top else 0 for y in range(128)]
    b[0]=3;b[25]=0;b[45]=14
    if kind==2 and not (order_case and n==64):
        # Highest air at sea-1 exercises swamp's material-kind scan.
        b[63]=0;b[64:]=[14]*64
    elif kind==3:
        b[55:64]=[1]*9
    return b


def ordinary(b,depth,mat,word,override=None):
    mat=list(mat)
    if override is not None:mat[0]=mat[1]=override
    top,filler=mat[:2];remaining=-1;used=0
    for y in range(127,0,-1):
        state=b[y]
        if state==3:continue
        if state==0:remaining=-1;continue
        if override is not None:top=filler=override
        if state==2:
            if remaining==-1:
                if depth<=0:top,filler=0,mat[3]
                elif 60<=y<=65:top,filler=mat[:2]
                if y<64 and top==0:top=mat[4]
                remaining=depth
                if y>=63:b[y]=top
                elif y<64-7-depth:b[y]=mat[2];top=0;filler=mat[3]
                else:b[y]=filler
            elif remaining>0:
                b[y]=filler;remaining-=1
                if remaining==0 and filler in (9,17):
                    remaining=max(y-64,0)+word()%4;used+=1;filler=7
            else:b[y]=mat[3]
        elif state==1:b[y]=mat[4]
    return used


def mesa(b,depth,noise,band,ceiling,forest,table):
    for state in reversed(b):
        if state==1:HITS['mesa_abort']+=1;return
        if state!=0:break
    positive=np.cos(F(F(noise*F(1/3))*F(np.pi)))>0
    remain=-1;seen=False;processed=0;top=False;filler=14
    def colored(y):
        shift=F(band*F(4))
        offset=int(np.copysign(np.floor(abs(shift)+F(.5)),shift))
        color=table[((y+offset+192)&MASK)%192]
        return 14 if color==16 else 15 if color==0 else 17+color
    for y in range(127,-1,-1):
        state=b[y]
        if state==3:break
        filled=False
        if state==0:
            if y<=ceiling and not seen:b[y]=state=2;filled=True;HITS['pillar_fill']+=1
        else:seen=True
        if processed>=15:continue
        if state==0:remain=-1;continue
        if state!=2:continue
        if remain==-1:
            top=False
            if depth<=0:filler=2
            elif 60<=y<=65:filler=14
            remain=depth+max(0,y-64)
            if y>=63:
                if forest and y>64+33+2*depth:
                    b[y]=16 if positive else 4;HITS['forest']+=1
                elif y>64+10+depth:b[y]=14 if positive else colored(y)
                else:b[y]=17;top=True
            else:b[y]=filler
        elif remain>0:
            remain-=1;b[y]=18 if top else colored(y)
        if not filled:processed+=1


def legacy_mesa(b,depth,noise,band,pillar,forest,table):
    remain=-1;processed=0;top=False;clay=15;filler=14
    positive=np.cos(F(F(noise*F(1/3))*F(np.pi)))>0
    offset=int(np.rint(F(band*F(2))))
    def color_at(y):return table[(y+64+offset)%64]
    for y in range(127,0,-1):
        state=b[y]
        if state==3:break
        filled=False
        if state in (0,1) and y < -35+int(pillar):
            b[y]=state=2;filled=True;HITS['legacy_fill']+=1
        if processed>=15:continue
        if state==0:remain=-1;continue
        if state!=2:continue
        color=None
        if remain==-1:
            top=False
            if depth<=0:filler=2
            elif 60<=y<=65:filler=14
            remain=depth+max(0,y-64)
            if y>=63:
                if forest and y>64+23+2*depth:
                    b[y]=16 if positive else 4;HITS['legacy_forest']+=1
                elif y>64+3+depth:
                    color=(16 if positive else color_at(y)) if 65<=y<=128 else 1
                else:b[y]=17;top=True
            elif filler==clay:color=1
            else:b[y]=filler
        elif remain>0:remain-=1;color=1 if top else color_at(y)
        if color==16:b[y]=14
        elif color is not None:clay=15 if color==0 else 17+color;b[y]=clay
        if not filled:processed+=1


def export(include_legacy=False,with_steep=False):
    HITS.clear();fixed=states();frozen=permutations(42);table=bands(42)
    fields=initialize(42,[('clay_bands_offset',-8,[1]),('badlands_surface',-6,[1,1,1]),
        ('badlands_pillar',-2,[1,1,1,1]),('badlands_pillar_roof',-8,[1])])
    legacy_records,legacy_bands=legacy_setup(42)
    rng=np.random.RandomState(123)
    def word():return int(rng.randint(0,2**32,dtype=np.uint32))
    def uniform():return F(word()/2**32)
    for _ in range(137):word()
    rows=[None]*256
    current=[terrain(z*16+x,(x+2*z)%(6 if include_legacy else 5),with_steep) for x in range(16) for z in range(16)]
    original=[list(b) for b in current]
    def slope(columns,x,z):
        def height(a,b):
            column=columns[a*16+b]
            return next((y for y in range(127,0,-1) if column[y]!=0),0)
        return (height(x,min(15,z+1))-height(x,max(0,z-1))>3
            or height(max(0,x-1),z)-height(min(15,x+1),z)>3)
    for x in range(16):
        for z in range(16):
            n=z*16+x;kind=(x+2*z)%(6 if include_legacy else 5);wx,wz=F(x-32),F(z+16)
            biome=(n//5)%6 if include_legacy else n%6
            noise=F((-12,0,6,10)[(n//4)%4] if with_steep else (-9,0,6,10)[n%4]);b=list(current[x*16+z])
            floor=2+(word()&3);b[:floor]=[3]*floor
            depth=used=0
            if kind==2:
                swamp=simplex(fixed[4],F(wx*F(.25)),F(wz*F(.25)))
                if swamp>0:
                    hit=next((y for y in range(127,-1,-1) if b[y]==0),None)
                    if hit==63:
                        b[hit]=1;HITS['swamp_water']+=1
                        if swamp<F(.12):b[hit+1]=13;HITS['swamp_lily']+=1
            if kind==3:
                first=octave(frozen[:4],F(wx*F(.1)),F(wz*F(.1)))
                second=octave(frozen[4:],F(wx*F(.9765624403953552)),F(wz*F(.9765624403953552)))
                v=min(first,abs(noise));lo=hi=F(0)
                if v>F(1.8):
                    amp=min(F(F(np.ceil(F(abs(second)*F(40))))+F(14)),F(F(v*v)*F(.8)))
                    lo=F(F(F(65)-amp)-F(7));hi=F(amp+F(65))
                limit=word()%4+2;threshold=word()%10+82;count=0
                for y in range(127,-1,-1):
                    state=b[y]
                    if state==3:break
                    if int(lo)<y<int(hi):
                        if state==0 and uniform()>F(.01):state=b[y]=12;HITS['frozen_ice']+=1
                        elif state==1 and y<64 and lo!=0 and uniform()>F(.15):state=b[y]=12;HITS['frozen_ice']+=1
                    if y<=word()%5:b[y]=3
                    elif state==12 and count<=limit and y>threshold:b[y]=11;count+=1
            override=None
            if with_steep:
                current[x*16+z]=b
                if kind in (1,2,3):
                    selected=slope(current,x,z)
                    if selected!=slope(original,x,z):HITS['changed_neighbor_decision']+=1
                    if selected:override=12 if n%4==0 else 2;HITS['steep_kind%d'%kind]+=1
            if kind==4:
                depth=int(F(F(uniform()*F(.25))+F(F(noise*F(1/3))+F(3))))
                band=sample(fields[0],[wx,F(0),wz]);height=F(0)
                if biome==1:
                    a=sample(fields[1],[wx,F(0),wz]);p=sample(fields[2],[F(wx*F(.2)),F(0),F(wz*F(.2))])
                    v=min(abs(F(a*F(8.25))),F(p*F(15)))
                    if v>0:
                        roof=sample(fields[3],[F(wx*F(.75)),F(0),F(wz*F(.75))])
                        cap=F(F(np.ceil(F(abs(F(roof*F(1.5)))*F(50))))+F(24))
                        height=F(min(cap,F(F(v*v)*F(2.5)))+F(64))
                mesa(b,depth,noise,band,int(np.floor(height))+64,biome==4,table)
            elif kind==5:
                def legacy_sample(indices,x,z):
                    v,f=F(0),F(1)
                    for i in indices:
                        v=F(v+F(simplex(legacy_records[i][1],F(x*f),F(z*f))/f));f=F(f*F(.5))
                    return v
                depth=int(F(F(F(uniform()*F(.25))+F(noise*F(1/3)))+F(3)))
                band=legacy_sample((5,),F(wx*F(1/512)),F(wz*F(1/512)));height=F(0)
                if biome==1:
                    v=min(legacy_sample(range(4),F(wx*F(.25)),F(wz*F(.25))),abs(noise))
                    if v>0:
                        roof=legacy_sample((4,),F(wx*F(1/512)),F(wz*F(1/512)))
                        cap=F(F(np.ceil(F(abs(roof)*F(50))))+F(14))
                        height=F(min(cap,F(F(v*v)*F(2.5)))+F(64))
                legacy_mesa(b,depth,noise,band,height,biome==4,legacy_bands)
            elif kind:
                depth=int(F(F(F(noise*F(1/3))+F(uniform()*F(.25)))+F(3)))
                used=ordinary(b,depth,[9,9,10,2,1] if n%2 else [4,5,10,2,1],word,override)
                HITS['sand_draws']+=used
            current[x*16+z]=b
            h=14695981039346656037
            for value in b:h=((h^value)*1099511628211)&MASK
            rows[n]='{UINT64_C(0x%016x),%d,%d,%d},'%(h,floor,depth,used)
    branches=['pillar_fill','forest','swamp_water','swamp_lily','frozen_ice','sand_draws']
    if include_legacy:branches+=['legacy_fill','legacy_forest']
    if with_steep:branches+=['steep_kind1','steep_kind2','steep_kind3','changed_neighbor_decision']
    for branch in branches:
        if not HITS[branch]:raise ValueError('Fixture misses '+branch)
    name='mixedOverworldSteep' if with_steep else 'mixedOverworldBoth' if include_legacy else 'mixedOverworld'
    return '\n'.join(['/* Generated by bedrock_mixed_overworld_export.py; branch hits '+str(dict(HITS))+' */',
        'static const struct { uint64_t hash; int floor,depth,draws; } '+name+'[256]={',*rows,'};',
        'static const uint32_t '+name+'Next[4]={'+','.join('0x%08xu'%word() for _ in range(4))+'};',''])


if __name__=='__main__':
    Path(__file__).with_name('bedrock_mixed_overworld_fixtures.h').write_text(export(),encoding='ascii')
    Path(__file__).with_name('bedrock_mixed_overworld_both_fixtures.h').write_text(export(True),encoding='ascii')
    Path(__file__).with_name('bedrock_mixed_overworld_steep_fixtures.h').write_text(export(True,True),encoding='ascii')
