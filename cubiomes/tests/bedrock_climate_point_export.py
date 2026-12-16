"""Native 0x33ad410 point climate vectors; independent seeded NumPy model."""
from bedrock_climate_export import climate, sample
from bedrock_offset_export import graph
from bedrock_spline_export import F, evaluate
import numpy as np


def point(states, offset_graph, x, y, z):
    qx,qz=F(x//4),F(z//4)
    sx=sample(states[4],(qx,0,qz))
    sz=sample(states[4],(qz,qx,0))
    px,pz=F(F(sx*F(4))+qx),F(F(sz*F(4))+qz)
    values=[sample(states[i],(px,0,pz)) for i in [0,1,2,3,5]]
    w=values[4]
    ridge=F(F(F(abs(F(abs(w)-F(.6666667))))-F(.33333334))*F(-3))
    offset=F(evaluate(offset_graph,np.array([values[2],values[3],ridge,w],dtype=np.float32))-F(.50375))
    short_y=((y+32768)%65536)-32768
    depth=F(F(F(1)-F(F(short_y)*F(1/128)))+offset)
    values.insert(4,depth)
    return [int(F(v*F(10000))) for v in values]


if __name__ == '__main__':
    root=graph()
    points=[(0,0,0),(1,1,1),(-1,2,-1),(-4,3,-4),(-5,54,7),
            (8,-64,-9),(12345,319,-34567),(-100,32767,200),
            (-100,32768,200),(-100,65536,200),(-100,-32769,200),
            (29999999,63,-29999999),(30000000,-1,30000000),(-30000000,-2147483648,30000000)]
    print('/* Native-transcribed point climate inputs; no biome/game observations. */')
    print('static const ClimatePointFixture climatePointFixtures[] = {')
    for seed in [0,1,42,4294967297,0xffffffffffffffff,0x8000000000000000]:
        states=list(climate(seed))
        for xyz in points:
            coords=','.join(map(str,xyz))
            values=','.join(map(str,point(states,root,*xyz)))
            print(f'{{UINT64_C(0x{seed:016x}),{{{coords}}},{{{values}}}}},')
    print('};')
