"""Independent NumPy 4x4 preliminary-height surface lower-bound fixture."""
import argparse
from pathlib import Path
import numpy as np
from bedrock_terrain_column_export import climate,sample,F,evaluate,OFFSET,FACTOR
from bedrock_blending_export import blend
from bedrock_preliminary_height_export import height

def render():
    rows=['/* Independent NumPy preliminary-height surface lower bounds. */',
          'static const struct { uint64_t seed; int originX,originZ,blended; int expected[16]; } surfaceLowerFixtures[]={']
    for seed,ox,oz,blended in ((0,0,0,0),(1,-16,32,0),(42,-512,-512,1)):
        states=list(climate(seed));out=[]
        for x in range(4):
            for z in range(4):
                qx=ox//4+x;qz=oz//4+z
                sx=sample(states[4],[F(qx),0,F(qz)]);sz=sample(states[4],[F(qz),F(qx),0])
                px,pz=F(F(sx*F(4))+F(qx)),F(F(sz*F(4))+F(qz))
                c,e,w=[sample(states[i],[px,0,pz]) for i in (2,3,5)]
                ridge=F(F(-3)*F(abs(F(abs(w)-F(.6666667)))-F(.33333334)))
                coords=np.array([c,e,ridge,w],dtype=np.float32)
                p=[F(evaluate(OFFSET,coords)-F(.50375)),F(evaluate(FACTOR,coords)*F(128)),F(0)]
                if blended: p=blend(p,F(14),F(63.75))
                h=height(*p[:2],-64,320)
                wrapped=((h-8+32768)%65536)-32768
                out.append(wrapped+64)
        rows.append('{UINT64_C(%d),%d,%d,%d,{%s}},'%(seed,ox,oz,blended,','.join(map(str,out))))
    return '\n'.join(rows+['};',''])
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--check',action='store_true');a=p.parse_args()
    path=Path(__file__).with_name('bedrock_surface_lower_fixtures.h');data=render()
    if a.check:
        if path.read_text(encoding='ascii')!=data:raise ValueError('Lower-bound fixtures differ')
    else:path.write_text(data,encoding='ascii')
