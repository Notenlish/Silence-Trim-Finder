"""Independent controlled mixed Nether chunk oracle; not game terrain parity."""
from pathlib import Path
import numpy as np
from bedrock_nether_sample_export import records, point, F

# Tokens: air, water, lava, stone, netherrack, gravel, soul_sand,
# soul_soil, basalt, blackstone, bedrock.
COLUMN=[4,3,0,4,4,1,4,4,4,2,4,3,4,0,4,4,4,1,4,4]


def export():
    rng=np.random.RandomState(123)
    def word(): return int(rng.randint(0,2**32,dtype=np.uint32))
    def uniform(): return F(word()/2**32)
    def depth(surface):return int(F(F(F(F(surface)*F(.3333333432674408))+F(uniform()*F(.25)))+F(3)))
    ordinary=records(42)
    capped=[records(42+i,0,1)[0] for i in range(4)]
    blocks=[0]*(256*20);results=[None]*256
    def choose(tokens,offset,x,z,sea):
        best=F(-1);chosen=tokens[0]
        for i,token in enumerate(tokens):
            value=point(capped[offset+i],[F(F(x)*F(.0625)),F(sea),F(F(z)*F(.0625))])
            if value>best:best=value;chosen=token
        return chosen
    def sample(x,y,z):
        total=F(0);frequency=F(1)
        for record in ordinary:
            total=F(total+F(point(record,[F(F(v)*frequency) for v in (x,y,z)])/frequency))
            frequency=F(frequency*F(.5))
        return total
    for x in range(16):
        for z in range(16):
            i=z*16+x;kind=(x+2*z)%3;sea=4+(i%2)*4;surface=(-9,0,6)[i%3]
            wx,wz=x-32,z+16;b=COLUMN.copy()
            floor=2+(word()&3);roof=word()%5+1
            b[:floor]=[10]*floor;b[-roof:]=[10]*roof
            if kind==0:
                soul=F(sample(wx,wz,0)+F(uniform()*F(.2)))>0
                gravel=F(sample(wx,109,wz)+F(uniform()*F(.2)))>0
                a=depth(surface);c=0;counter=-1;top=filler=4
                for y in range(19,-1,-1):
                    if b[y]==0:counter=-1
                    elif b[y]==4:
                        if counter==-1:
                            if a<=0:top,filler=0,4
                            elif sea-4<=y<=sea+1:
                                top=filler=4
                                if gravel:top=5
                                if soul:top=filler=6
                            if y<sea and top==0:top=2
                            counter=a;b[y]=top if y>=sea-1 else filler
                        elif counter>0:counter-=1;b[y]=filler
            else:
                f=choose([8,9] if kind==1 else [6,7],0,wx,wz,sea)
                ceil=8 if kind==1 else choose([6,7],2,wx,wz,sea)
                patch=kind==2 and point(capped[0],[F(F(wx)*F(.03125)),F(109),F(F(wz)*F(.03125))])>0
                a,c=depth(surface),depth(surface)
                def solid(token):return token not in (0,1,2)
                def paint(start,end,token,patched):
                    end=min(20,max(-1,end));step=1 if end>start else -1
                    for y in range(start,end,step):
                        if not solid(b[y]):break
                        b[y]=5 if patched and sea-5<=y<=sea else token
                previous=solid(b[0])
                for y in range(20):
                    current=solid(b[y])
                    if current!=previous:
                        if current:paint(y,y+c,ceil,False)
                        else:paint(y-1,y-1-a,f,patch)
                        previous=current
                    if b[y]==3:b[y]=4
                    elif b[y]==1:b[y]=2
            blocks[(x*16+z)*20:(x*16+z+1)*20]=b
            results[i]=[floor,roof,a,c]
    digest=14695981039346656037
    for value in blocks+[v for row in results for v in row]:
        digest=((digest^(value&0xffffffff))*1099511628211)&((1<<64)-1)
    return ('/* Independent NumPy controlled mixed chunk. */\n'
            'static const uint64_t mixedNetherHash=UINT64_C(0x%016x);\n'
            'static const uint32_t mixedNetherNext[4]={%s};\n')%(digest,','.join('0x%08xu'%word() for _ in range(4)))


if __name__=='__main__':
    Path(__file__).with_name('bedrock_mixed_nether_fixtures.h').write_text(export(),encoding='ascii')
