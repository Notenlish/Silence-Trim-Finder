"""Independent NumPy model of native terrain patch construction.

Native 0x308dd60 / 0x308dae0; synthetic provider inputs, no game execution.
"""
import numpy as np
from bedrock_blending_export import bits
F=np.float32


def inputs(case):
    heights=[]
    present=[]
    for x in range(-5,6):
        for z in range(-5,6):
            heights.append(F((x*13-z*7)/16))
            present.append([False, x==0 and z==0, x==5 and z==3,
                            (x*3+z)%5==0, True][case])
    return heights,present


def build(heights,present):
    nearest=[F(np.finfo(F).max)]*4
    totals=[F(0)]*4
    weights=[F(0)]*4
    found=False
    for x in range(-5,6):
        for z in range(-5,6):
            k=(x+5)*11+z+5
            if x*x+z*z>36 or not present[k]:continue
            found=True
            for c in range(4):
                cx,cz=divmod(c,2)
                for p in range(4):
                    sx,sz=divmod(p,2)
                    dx,dz=F(x+sx-cx),F(z+sz-cz)
                    d=F(np.sqrt(F(F(dz*dz)+F(dx*dx))))
                    nearest[c]=min(nearest[c],d)
                    w=F(min(1,max(0,F(F(F(4)-d)*F(.25)))))
                    totals[c]=F(F(w*heights[k])+totals[c])
                    weights[c]=F(w+weights[c])
    values=[]
    for c in range(4):
        values.extend([nearest[c],F(totals[c]/weights[c]) if weights[c]>0 else F(0)])
    return found,values if found else [F(0)]*8


if __name__=='__main__':
    print('/* Independent native patch build: synthetic optional provider heights. */')
    print('static const PatchBuildFixture patchBuildFixtures[] = {')
    for case in range(5):
        h,p=inputs(case)
        found,result=build(h,p)
        print('{{'+','.join(map(bits,h))+'},{'+','.join(str(int(v)) for v in p)+'},'
              +str(int(found))+',{'+','.join(map(bits,result))+'}},')
    print('};')
